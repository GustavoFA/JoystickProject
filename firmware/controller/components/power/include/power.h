// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include <stdbool.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Configure the power button pin and detect whether the chip woke from deep sleep.
 * @return ESP_OK on success, or an error code from the GPIO driver.
 */
esp_err_t power_init(void);

/**
 * @brief Raw state of the power button (not debounced).
 * @return true if pressed.
 */
bool power_button_is_pressed(void);

/**
 * @brief Whether this boot was a wake-up from deep sleep (power button).
 * @return true if the chip woke from deep sleep.
 */
bool power_woke_from_sleep(void);

/**
 * @brief Enter deep sleep. The power button (low level) wakes the chip, which then reboots.
 *
 * Call it only after the power button has been released, otherwise the chip wakes up immediately.
 */
void power_enter_deep_sleep(void) __attribute__((noreturn));

#ifdef __cplusplus
}
#endif
