// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create the input task (reads the buttons and sticks at a fixed period).
 *
 * buttons_init(), sticks_init() and power_init() must be called before.
 *
 * @return ESP_OK on success, ESP_ERR_NO_MEM if the task could not be created.
 */
esp_err_t input_task_start(void);

#ifdef __cplusplus
}
#endif
