// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

// Pin map for the EVK (ESP32 DevKit 30 pins on breadboard)

#pragma once
#include "driver/gpio.h"

/* Status LED (RGB) */
#define BOARD_LED_R_GPIO     GPIO_NUM_25
#define BOARD_LED_G_GPIO     GPIO_NUM_26
#define BOARD_LED_B_GPIO     GPIO_NUM_27
#define BOARD_LED_ACTIVE_LOW (0) /* 1 = common anode, 0 = common cathode */

/* Action buttons (to GND, internal pull-up: pressed = low) */
#define BOARD_BTN_A_GPIO GPIO_NUM_13
#define BOARD_BTN_B_GPIO GPIO_NUM_14
#define BOARD_BTN_X_GPIO GPIO_NUM_16
#define BOARD_BTN_Y_GPIO GPIO_NUM_17

/* Connection mode switch (SPDT: common to GPIO, one side to GND, other side open).
 * Internal pull-up: switch to GND = low = BLE, switch open = high = ESP-NOW. */
#define BOARD_MODE_SW_GPIO GPIO_NUM_4

/* Power button (to GND, internal pull-up: pressed = low).
 * Must be an RTC-capable GPIO to wake the chip from deep sleep. */
#define BOARD_BTN_POWER_GPIO GPIO_NUM_33

/* Reserved for the analog sticks (ADC1, works with the radio on): GPIO 32, 34, 35, 36. Spare: GPIO 39. */
