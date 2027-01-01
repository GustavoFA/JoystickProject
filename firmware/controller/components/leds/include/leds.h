// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief LED states (see docs for colors and patterns).
 */
typedef enum {
    LED_STATE_POWER_ON,      /**< Solid green */
    LED_STATE_NOT_CONNECTED, /**< Slow blinking blue */
    LED_STATE_CONNECTED,     /**< Three fast blue blinks, then solid green */
    LED_STATE_LOW_BATTERY,   /**< Fast blinking green */
    LED_STATE_CHARGING,      /**< Solid red */
    LED_STATE_OFF,           /**< LED off (before deep sleep) */
    LED_STATE_COUNT          /**< Number of states (not a valid state) */
} led_state_t;

/**
 * @brief Initialize the status LED (LEDC PWM on the RGB pins and the blink timer).
 *
 * The LED starts off.
 *
 * @return ESP_OK on success, or an error code from the LEDC or esp_timer drivers.
 */
esp_err_t leds_init(void);

/**
 * @brief Show a state on the LED.
 *
 * Safe to call from any task. Setting the state that is already active does nothing,
 * so a running blink pattern is not restarted.
 *
 * @param state State to display.
 */
void leds_set(led_state_t state);

#ifdef __cplusplus
}
#endif
