// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Connection modes selected by the mode switch.
 */
typedef enum {
    CONN_MODE_BLE,    /**< Bluetooth Low Energy (HID gamepad) */
    CONN_MODE_ESPNOW, /**< ESP-NOW to the USB dongle */
} conn_mode_t;

/**
 * @brief Configure the switch pin and read the mode once.
 *
 * The mode is only read at boot: changing the switch requires a restart.
 *
 * @return ESP_OK on success, or an error code from the GPIO driver.
 */
esp_err_t mode_switch_init(void);

/**
 * @brief Connection mode read by mode_switch_init().
 * @return The selected mode (CONN_MODE_BLE if called before init).
 */
conn_mode_t mode_switch_get(void);

/**
 * @brief Human-readable name of a mode, for logs.
 * @param mode Connection mode.
 * @return Constant string, never NULL.
 */
const char *mode_switch_name(conn_mode_t mode);

#ifdef __cplusplus
}
#endif
