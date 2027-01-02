// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Configure the button GPIOs as inputs with internal pull-ups.
 * @return ESP_OK on success, or an error code from the GPIO driver.
 */
esp_err_t buttons_init(void);

/**
 * @brief Read the raw (not debounced) state of all wired buttons.
 *
 * Debouncing is done by the caller (input_task), which reads at a fixed period.
 *
 * @return Bit mask using BTN_MASK(button_id_t), 1 = pressed.
 */
uint32_t buttons_read_raw(void);

#ifdef __cplusplus
}
#endif
