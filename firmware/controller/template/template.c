// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include <stdint.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the push button driver.
 * @return ESP_OK on success, or an error code.
 */
esp_err_t buttons_init(void);

/**
 * @brief Read the debounced state of all buttons.
 * @return Bitmask, one bit per button_id_t.
 */
uint32_t buttons_read(void);

#ifdef __cplusplus
}
#endif
