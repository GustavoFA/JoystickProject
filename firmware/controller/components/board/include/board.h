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

/* Stick click buttons (joystick module SW pin, to GND when pressed, internal pull-up) */
#define BOARD_BTN_L3_GPIO GPIO_NUM_18

/* Connection mode switch (SPDT: common to GPIO, one side to GND, other side open).
 * Internal pull-up: switch to GND = low = BLE, switch open = high = ESP-NOW. */
#define BOARD_MODE_SW_GPIO GPIO_NUM_4

/* Power button (to GND, internal pull-up: pressed = low).
 * Must be an RTC-capable GPIO to wake the chip from deep sleep. */
#define BOARD_BTN_POWER_GPIO GPIO_NUM_33

/* Analog sticks (ADC1 only: ADC2 cannot be used while the radio is on).
 * Stick modules must be powered from 3.3 V (the ADC does not read above ~3.1 V). */
#define BOARD_STICK_L_X_GPIO GPIO_NUM_34
#define BOARD_STICK_L_Y_GPIO GPIO_NUM_35
/* Right stick (not wired yet): X = GPIO 32, Y = GPIO 36. Spare: GPIO 39. */
