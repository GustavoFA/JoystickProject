// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "leds.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "board.h"
#include "driver/ledc.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_timer.h"

static const char *TAG = "leds";

/* PWM configuration */
#define LEDS_SPEED_MODE (LEDC_LOW_SPEED_MODE)
#define LEDS_TIMER      (LEDC_TIMER_0)
#define LEDS_RESOLUTION (LEDC_TIMER_8_BIT) /* Duty 0..255 */
#define LEDS_FREQ_HZ    (5000U)
#define LEDS_DUTY_MAX   (255U)

/* Brightness limit (0..255). High-brightness LEDs are very bright at full duty. */
#define LEDS_MAX_BRIGHTNESS (64U)

/* Blink timings (time of each on or off phase) */
#define LEDS_BLINK_SLOW_MS    (500U)
#define LEDS_BLINK_FAST_MS    (150U)
#define LEDS_CONNECTED_BLINKS (3U)

#define LEDS_US_PER_MS (1000ULL)

typedef enum { LEDS_CH_RED = 0, LEDS_CH_GREEN, LEDS_CH_BLUE, LEDS_CH_COUNT } leds_channel_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} leds_color_t;

/**
 * @brief How a state is displayed.
 *
 * - phase_ms == 0: solid color_on.
 * - phase_ms > 0:  alternates color_on / color_off, each for phase_ms.
 *   - blink_count == 0: blinks forever.
 *   - blink_count > 0:  after blink_count blinks, shows final_color (solid).
 */
typedef struct {
    leds_color_t color_on;
    leds_color_t color_off;
    uint32_t phase_ms;
    uint32_t blink_count;
    leds_color_t final_color;
} leds_pattern_t;

/* Colors used in the pattern table (brace initializers, so they work in static tables) */
// clang-format off
#define COLOR_OFF   {0U, 0U, 0U}
#define COLOR_RED   {255U, 0U, 0U}
#define COLOR_GREEN {0U, 255U, 0U}
#define COLOR_BLUE  {0U, 0U, 255U}
// clang-format on

static const leds_pattern_t s_patterns[LED_STATE_COUNT] = {
    [LED_STATE_POWER_ON] = {COLOR_GREEN, COLOR_OFF, 0U, 0U, COLOR_OFF},
    [LED_STATE_NOT_CONNECTED] = {COLOR_BLUE, COLOR_OFF, LEDS_BLINK_SLOW_MS, 0U, COLOR_OFF},
    [LED_STATE_CONNECTED] = {COLOR_BLUE, COLOR_OFF, LEDS_BLINK_FAST_MS, LEDS_CONNECTED_BLINKS, COLOR_GREEN},
    [LED_STATE_LOW_BATTERY] = {COLOR_GREEN, COLOR_OFF, LEDS_BLINK_FAST_MS, 0U, COLOR_OFF},
    [LED_STATE_CHARGING] = {COLOR_RED, COLOR_OFF, 0U, 0U, COLOR_OFF},
    [LED_STATE_OFF] = {COLOR_OFF, COLOR_OFF, 0U, 0U, COLOR_OFF},
};

static const gpio_num_t s_gpio[LEDS_CH_COUNT] = {BOARD_LED_R_GPIO, BOARD_LED_G_GPIO, BOARD_LED_B_GPIO};
static const ledc_channel_t s_channel[LEDS_CH_COUNT] = {LEDC_CHANNEL_0, LEDC_CHANNEL_1, LEDC_CHANNEL_2};

/* Driver state, shared between leds_set() (any task) and the blink timer callback.
 * Protected by s_mutex. */
static SemaphoreHandle_t s_mutex = NULL;
static StaticSemaphore_t s_mutex_buffer;
static esp_timer_handle_t s_blink_timer = NULL;
static bool s_initialized = false;
static led_state_t s_state = LED_STATE_COUNT; /* No state shown yet */
static bool s_phase_on = false;
static uint32_t s_blinks_done = 0U;
static int64_t s_changed_at_us = 0; /* When the current state was set */

/**
 * @brief Apply a color to the three PWM channels, scaled by LEDS_MAX_BRIGHTNESS.
 */
static esp_err_t set_rgb(leds_color_t color)
{
    const uint8_t values[LEDS_CH_COUNT] = {color.r, color.g, color.b};

    for (uint32_t i = 0U; i < (uint32_t)LEDS_CH_COUNT; i++) {
        const uint32_t duty = ((uint32_t)values[i] * LEDS_MAX_BRIGHTNESS) / LEDS_DUTY_MAX;

        ESP_RETURN_ON_ERROR(ledc_set_duty(LEDS_SPEED_MODE, s_channel[i], duty), TAG, "set duty failed");
        ESP_RETURN_ON_ERROR(ledc_update_duty(LEDS_SPEED_MODE, s_channel[i]), TAG, "update duty failed");
    }

    return ESP_OK;
}

/**
 * @brief Blink timer callback: toggles between the on and off colors of the current pattern.
 *
 * Runs in the esp_timer task.
 */
static void blink_timer_cb(void *arg)
{
    (void)arg;

    (void)xSemaphoreTake(s_mutex, portMAX_DELAY);

    if (s_state < LED_STATE_COUNT) {
        const leds_pattern_t *pattern = &s_patterns[s_state];
        const int64_t half_phase_us = ((int64_t)pattern->phase_ms * (int64_t)LEDS_US_PER_MS) / 2;

        /* Ignore a callback that was already waiting for the mutex when leds_set() changed the state:
         * it belongs to the old pattern (solid states have no blinking at all). */
        if ((pattern->phase_ms == 0U) || ((esp_timer_get_time() - s_changed_at_us) < half_phase_us)) {
            (void)xSemaphoreGive(s_mutex);
            return;
        }

        s_phase_on = !s_phase_on;

        if (s_phase_on) {
            (void)set_rgb(pattern->color_on);
        } else {
            s_blinks_done++;

            if ((pattern->blink_count != 0U) && (s_blinks_done >= pattern->blink_count)) {
                /* Finite pattern finished: stay on the final color */
                (void)esp_timer_stop(s_blink_timer);
                (void)set_rgb(pattern->final_color);
            } else {
                (void)set_rgb(pattern->color_off);
            }
        }
    }

    (void)xSemaphoreGive(s_mutex);
}

esp_err_t leds_init(void)
{
    const ledc_timer_config_t timer_cfg = {
        .speed_mode = LEDS_SPEED_MODE,
        .duty_resolution = LEDS_RESOLUTION,
        .timer_num = LEDS_TIMER,
        .freq_hz = LEDS_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    const esp_timer_create_args_t blink_timer_args = {
        .callback = blink_timer_cb,
        .arg = NULL,
        .dispatch_method = ESP_TIMER_TASK,
        .name = "leds_blink",
    };

    s_mutex = xSemaphoreCreateMutexStatic(&s_mutex_buffer);
    ESP_RETURN_ON_FALSE(s_mutex != NULL, ESP_ERR_NO_MEM, TAG, "mutex creation failed");

    ESP_RETURN_ON_ERROR(esp_timer_create(&blink_timer_args, &s_blink_timer), TAG, "blink timer creation failed");

    ESP_RETURN_ON_ERROR(ledc_timer_config(&timer_cfg), TAG, "timer config failed");

    for (uint32_t i = 0U; i < (uint32_t)LEDS_CH_COUNT; i++) {
        const ledc_channel_config_t channel_cfg = {
            .gpio_num = s_gpio[i],
            .speed_mode = LEDS_SPEED_MODE,
            .channel = s_channel[i],
            .timer_sel = LEDS_TIMER,
            .duty = 0U,
            .hpoint = 0,
            .flags.output_invert = BOARD_LED_ACTIVE_LOW, /* Common anode: invert so duty 0 = off */
        };
        ESP_RETURN_ON_ERROR(ledc_channel_config(&channel_cfg), TAG, "channel %lu config failed", (unsigned long)i);
    }

    s_initialized = true;
    ESP_LOGI(TAG, "initialized");

    return set_rgb((leds_color_t)COLOR_OFF);
}

void leds_set(led_state_t state)
{
    if (!s_initialized) {
        ESP_LOGW(TAG, "leds_set() called before leds_init()");
        return;
    }

    if (state >= LED_STATE_COUNT) {
        ESP_LOGW(TAG, "invalid state %d", (int)state);
        return;
    }

    (void)xSemaphoreTake(s_mutex, portMAX_DELAY);

    if (state != s_state) {
        const leds_pattern_t *pattern = &s_patterns[state];

        /* Returns ESP_ERR_INVALID_STATE if the timer was not running: not an error here */
        (void)esp_timer_stop(s_blink_timer);

        s_state = state;
        s_phase_on = true;
        s_blinks_done = 0U;
        s_changed_at_us = esp_timer_get_time();
        (void)set_rgb(pattern->color_on); /* Errors are already logged by set_rgb() */

        if (pattern->phase_ms > 0U) {
            const uint64_t period_us = (uint64_t)pattern->phase_ms * LEDS_US_PER_MS;

            if (esp_timer_start_periodic(s_blink_timer, period_us) != ESP_OK) {
                ESP_LOGE(TAG, "failed to start blink timer");
            }
        }
    }

    (void)xSemaphoreGive(s_mutex);
}
