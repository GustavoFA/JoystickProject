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
    LED_STATE_NOT_CONNECTED, /**< Blinking blue */
    LED_STATE_CONNECTED,     /**< Blue blink, then green */
    LED_STATE_LOW_BATTERY,   /**< Blinking green */
    LED_STATE_CHARGING,      /**< Solid red */
} led_state_t;

/**
 * @brief Initialize the status LED (LEDC PWM on the RGB pins).
 *
 * The LED starts off.
 *
 * @return ESP_OK on success, or an error code from the LEDC driver.
 */
esp_err_t leds_init(void);

/**
 * @brief Show a state on the LED.
 *
 * @note First version: blinking patterns are not implemented yet,
 *       blinking states are shown with a solid color.
 *
 * @param state State to display.
 */
void leds_set(led_state_t state);

#ifdef __cplusplus
}
#endif
