// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Button identifiers. Each value is the bit position of the button in gamepad_report_t.buttons.
 */
typedef enum {
    BTN_A = 0,
    BTN_B,
    BTN_X,
    BTN_Y,
    BTN_DPAD_UP,
    BTN_DPAD_DOWN,
    BTN_DPAD_LEFT,
    BTN_DPAD_RIGHT,
    BTN_L1,
    BTN_L2,
    BTN_R1,
    BTN_R2,
    BTN_START,
    BTN_SELECT,
    BTN_L3,   /**< Left stick click */
    BTN_R3,   /**< Right stick click */
    BTN_COUNT /**< Number of buttons (not a valid button) */
} button_id_t;

/** @brief Bit mask of one button inside gamepad_report_t.buttons. */
#define BTN_MASK(id) (1UL << (uint32_t)(id))

/**
 * @brief Complete state of the controller at one instant.
 */
typedef struct {
    uint32_t buttons; /**< One bit per button_id_t, 1 = pressed */
    int16_t lx;       /**< Left stick X */
    int16_t ly;       /**< Left stick Y */
    int16_t rx;       /**< Right stick X */
    int16_t ry;       /**< Right stick Y */
} gamepad_report_t;

#ifdef __cplusplus
}
#endif
