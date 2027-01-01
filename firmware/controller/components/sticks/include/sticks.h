// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Full-scale value of a stick axis. */
#define STICKS_AXIS_MAX (32767)

/**
 * @brief Stick identifiers.
 */
typedef enum {
    STICK_LEFT,
    STICK_RIGHT,
    STICK_COUNT /**< Number of sticks (not a valid stick) */
} stick_id_t;

/**
 * @brief Stick position. Each axis goes from -STICKS_AXIS_MAX to +STICKS_AXIS_MAX, 0 = center.
 *
 * Convention: +x = right, +y = up.
 */
typedef struct {
    int16_t x;
    int16_t y;
} stick_pos_t;

/**
 * @brief Raw ADC readings of a stick (0..4095), used to measure the range of a module.
 */
typedef struct {
    int x;
    int y;
} stick_raw_t;

/**
 * @brief Configure the ADC channels of the wired sticks and calibrate their center.
 *
 * The sticks must not be touched during init (about 30 ms), since the resting position is measured here.
 *
 * @return ESP_OK on success, or an error code from the ADC driver.
 */
esp_err_t sticks_init(void);

/**
 * @brief Read, filter and scale the position of a stick.
 *
 * Call it at a fixed period (the filter assumes regular samples).
 *
 * @param id  Stick to read.
 * @param out Position, or {0, 0} if the stick is not wired.
 * @return ESP_OK, ESP_ERR_NOT_SUPPORTED if the stick is not wired, or an ADC error.
 */
esp_err_t sticks_read(stick_id_t id, stick_pos_t *out);

/**
 * @brief Read the raw ADC values of a stick, without filter or calibration.
 *
 * @param id  Stick to read.
 * @param out Raw values.
 * @return ESP_OK, ESP_ERR_NOT_SUPPORTED if the stick is not wired, or an ADC error.
 */
esp_err_t sticks_read_raw(stick_id_t id, stick_raw_t *out);

#ifdef __cplusplus
}
#endif
