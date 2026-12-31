// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

// Pin map for the EVK (ESP32 DevKit 30 pins on breadboard)

#pragma once
#include "driver/gpio.h"

/* Status LED (RGB) */
#define BOARD_LED_R_GPIO     GPIO_NUM_25
#define BOARD_LED_G_GPIO     GPIO_NUM_26
#define BOARD_LED_B_GPIO     GPIO_NUM_27
#define BOARD_LED_ACTIVE_LOW (1) /* 1 = common anode, 0 = common cathode */
