// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "leds.h"

#include <stdbool.h>
#include <stdint.h>

#include "board.h"
#include "driver/ledc.h"
#include "esp_check.h"
#include "esp_log.h"

static const char *TAG = "leds";

/* PWM configuration */
#define LEDS_SPEED_MODE (LEDC_LOW_SPEED_MODE)
#define LEDS_TIMER      (LEDC_TIMER_0)
#define LEDS_RESOLUTION (LEDC_TIMER_8_BIT) /* Duty 0..255 */
#define LEDS_FREQ_HZ    (5000U)
#define LEDS_DUTY_MAX   (255U)

/* Brightness limit (0..255). High-brightness LEDs are very bright at full duty. */
#define LEDS_MAX_BRIGHTNESS (64U)

typedef enum { LEDS_CH_RED = 0, LEDS_CH_GREEN, LEDS_CH_BLUE, LEDS_CH_COUNT } leds_channel_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} leds_color_t;

static const gpio_num_t s_gpio[LEDS_CH_COUNT] = {BOARD_LED_R_GPIO, BOARD_LED_G_GPIO, BOARD_LED_B_GPIO};
static const ledc_channel_t s_channel[LEDS_CH_COUNT] = {LEDC_CHANNEL_0, LEDC_CHANNEL_1, LEDC_CHANNEL_2};

static const leds_color_t COLOR_OFF = {0U, 0U, 0U};
static const leds_color_t COLOR_RED = {255U, 0U, 0U};
static const leds_color_t COLOR_GREEN = {0U, 255U, 0U};
static const leds_color_t COLOR_BLUE = {0U, 0U, 255U};

static bool s_initialized = false;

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

esp_err_t leds_init(void)
{
    const ledc_timer_config_t timer_cfg = {
        .speed_mode = LEDS_SPEED_MODE,
        .duty_resolution = LEDS_RESOLUTION,
        .timer_num = LEDS_TIMER,
        .freq_hz = LEDS_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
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

    return set_rgb(COLOR_OFF);
}

void leds_set(led_state_t state)
{
    leds_color_t color;

    if (!s_initialized) {
        ESP_LOGW(TAG, "leds_set() called before leds_init()");
        return;
    }

    switch (state) {
        case LED_STATE_POWER_ON:
            color = COLOR_GREEN;
            break;
        case LED_STATE_NOT_CONNECTED:
            color = COLOR_BLUE; /* TODO: blink */
            break;
        case LED_STATE_CONNECTED:
            color = COLOR_GREEN; /* TODO: blue blink first */
            break;
        case LED_STATE_LOW_BATTERY:
            color = COLOR_GREEN; /* TODO: blink */
            break;
        case LED_STATE_CHARGING:
            color = COLOR_RED;
            break;
        default:
            ESP_LOGW(TAG, "unknown state %d", (int)state);
            color = COLOR_OFF;
            break;
    }

    (void)set_rgb(color); /* Errors are already logged by set_rgb() */
}
