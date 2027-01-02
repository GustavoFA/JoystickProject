// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "input_task.h"

#include <stdbool.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "buttons.h"
#include "esp_log.h"
#include "gamepad_report.h"
#include "leds.h"
#include "power.h"
#include "sticks.h"

static const char *TAG = "input";

#define INPUT_TASK_PERIOD_MS   (5U)
#define INPUT_DEBOUNCE_SAMPLES (4U) /* 4 x 5 ms = 20 ms stable before a change is accepted */
#define INPUT_TASK_STACK_BYTES (3072U)
#define INPUT_TASK_PRIORITY    (5U)
#define INPUT_TASK_CORE        (1) /* Keep away from the radio stack, which runs on core 0 */

/* Stick logging: log when an axis moves more than this (avoids flooding the log) */
#define INPUT_STICK_LOG_THRESHOLD (2000)

/* Set to 1 to log raw ADC values every INPUT_RAW_LOG_PERIOD_MS, to measure raw_min / raw_max of a module */
#define INPUT_LOG_STICK_RAW     (0)
#define INPUT_RAW_LOG_PERIOD_MS (200U)

#define POWER_OFF_HOLD_MS     (2000U) /* Hold the power button this long to turn off */
#define POWER_RELEASE_POLL_MS (10U)
#define POWER_SETTLE_MS       (50U) /* After release: let the contact settle and the log flush */

/* A 5 ms period needs CONFIG_FREERTOS_HZ=1000 (the default 100 Hz tick is 10 ms) */
_Static_assert(pdMS_TO_TICKS(INPUT_TASK_PERIOD_MS) > 0U,
               "Tick too slow for INPUT_TASK_PERIOD_MS: set CONFIG_FREERTOS_HZ=1000");

static uint32_t s_stable = 0U;                     /* Debounced state, 1 = pressed */
static uint8_t s_debounce_count[BTN_COUNT] = {0U}; /* Consecutive samples that differ from s_stable */

static uint32_t s_power_hold_ms = 0U;
static bool s_power_armed = false; /* Ignore the power button until it has been released once after boot */

/**
 * @brief Update the debounced state with one raw sample.
 *
 * A button only changes state after its raw value differs from the stable value
 * for INPUT_DEBOUNCE_SAMPLES consecutive samples.
 */
static void debounce(uint32_t raw)
{
    for (uint32_t id = 0U; id < (uint32_t)BTN_COUNT; id++) {
        const uint32_t mask = BTN_MASK(id);

        if ((raw & mask) != (s_stable & mask)) {
            s_debounce_count[id]++;

            if (s_debounce_count[id] >= INPUT_DEBOUNCE_SAMPLES) {
                s_stable ^= mask;
                s_debounce_count[id] = 0U;
            }
        } else {
            s_debounce_count[id] = 0U;
        }
    }
}

/**
 * @brief Turn off: LED off, wait for the button to be released, then deep sleep. Does not return.
 */
static void power_off(void)
{
    ESP_LOGI(TAG, "power button held: turning off");
    leds_set(LED_STATE_OFF);

    /* Sleeping while the button is still pressed would wake the chip immediately */
    while (power_button_is_pressed()) {
        vTaskDelay(pdMS_TO_TICKS(POWER_RELEASE_POLL_MS));
    }
    vTaskDelay(pdMS_TO_TICKS(POWER_SETTLE_MS));

    power_enter_deep_sleep();
}

/**
 * @brief Track how long the power button is held and turn off after POWER_OFF_HOLD_MS.
 */
static void check_power_button(void)
{
    const bool pressed = power_button_is_pressed();

    if (!s_power_armed) {
        /* The press that woke the chip may still be going on: wait for a release first */
        s_power_armed = !pressed;
        return;
    }

    s_power_hold_ms = pressed ? (s_power_hold_ms + INPUT_TASK_PERIOD_MS) : 0U;

    if (s_power_hold_ms >= POWER_OFF_HOLD_MS) {
        power_off();
    }
}

static int32_t abs_diff(int16_t a, int16_t b)
{
    const int32_t diff = (int32_t)a - (int32_t)b;

    return (diff < 0) ? -diff : diff;
}

/**
 * @brief Log the report when the buttons change or a stick moves more than INPUT_STICK_LOG_THRESHOLD.
 */
static void log_report(const gamepad_report_t *report)
{
    static gamepad_report_t s_logged = {0};

    const bool buttons_changed = (report->buttons != s_logged.buttons);
    const bool sticks_moved = (abs_diff(report->lx, s_logged.lx) > INPUT_STICK_LOG_THRESHOLD) ||
                              (abs_diff(report->ly, s_logged.ly) > INPUT_STICK_LOG_THRESHOLD) ||
                              (abs_diff(report->rx, s_logged.rx) > INPUT_STICK_LOG_THRESHOLD) ||
                              (abs_diff(report->ry, s_logged.ry) > INPUT_STICK_LOG_THRESHOLD);

    if (buttons_changed || sticks_moved) {
        ESP_LOGI(TAG, "buttons: 0x%04lx  L: %6d %6d  R: %6d %6d", (unsigned long)report->buttons, report->lx,
                 report->ly, report->rx, report->ry);
        s_logged = *report;
    }
}

#if INPUT_LOG_STICK_RAW
/**
 * @brief Periodically log raw ADC values of the left stick (calibration helper).
 */
static void log_stick_raw(void)
{
    static uint32_t s_elapsed_ms = 0U;

    s_elapsed_ms += INPUT_TASK_PERIOD_MS;

    if (s_elapsed_ms >= INPUT_RAW_LOG_PERIOD_MS) {
        stick_raw_t raw;

        s_elapsed_ms = 0U;
        if (sticks_read_raw(STICK_LEFT, &raw) == ESP_OK) {
            ESP_LOGI(TAG, "left stick raw: x=%4d y=%4d", raw.x, raw.y);
        }
    }
}
#endif

static void input_task(void *arg)
{
    (void)arg;

    const TickType_t period = pdMS_TO_TICKS(INPUT_TASK_PERIOD_MS);
    TickType_t last_wake = xTaskGetTickCount();
    gamepad_report_t report = {0};

    for (;;) {
        stick_pos_t left = {0, 0};
        stick_pos_t right = {0, 0};

        debounce(buttons_read_raw());
        check_power_button();

        (void)sticks_read(STICK_LEFT, &left); /* Unwired sticks return {0, 0} */
        (void)sticks_read(STICK_RIGHT, &right);

        report.buttons = s_stable;
        report.lx = left.x;
        report.ly = left.y;
        report.rx = right.x;
        report.ry = right.y;

        log_report(&report);

#if INPUT_LOG_STICK_RAW
        log_stick_raw();
#endif

        vTaskDelayUntil(&last_wake, period);
    }
}

esp_err_t input_task_start(void)
{
    const BaseType_t created = xTaskCreatePinnedToCore(input_task, "input", INPUT_TASK_STACK_BYTES, NULL,
                                                       INPUT_TASK_PRIORITY, NULL, INPUT_TASK_CORE);

    return (created == pdPASS) ? ESP_OK : ESP_ERR_NO_MEM;
}
