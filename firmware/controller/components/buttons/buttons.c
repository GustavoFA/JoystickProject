// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "buttons.h"

#include <stddef.h>
#include <stdint.h>

#include "board.h"
#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "gamepad_report.h"

static const char *TAG = "buttons";

typedef struct {
    button_id_t id;
    gpio_num_t gpio;
} button_map_t;

/* Wired buttons. To add a button: define its pin in board.h and add one line here. */
static const button_map_t s_buttons[] = {
    {BTN_A, BOARD_BTN_A_GPIO}, {BTN_B, BOARD_BTN_B_GPIO},   {BTN_X, BOARD_BTN_X_GPIO},
    {BTN_Y, BOARD_BTN_Y_GPIO}, {BTN_L3, BOARD_BTN_L3_GPIO},
};

#define BUTTONS_WIRED_COUNT (sizeof(s_buttons) / sizeof(s_buttons[0]))

esp_err_t buttons_init(void)
{
    uint64_t pin_mask = 0U;

    for (size_t i = 0U; i < BUTTONS_WIRED_COUNT; i++) {
        pin_mask |= (1ULL << (uint32_t)s_buttons[i].gpio);
    }

    const gpio_config_t cfg = {
        .pin_bit_mask = pin_mask,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "gpio config failed");

    ESP_LOGI(TAG, "initialized (%u buttons)", (unsigned)BUTTONS_WIRED_COUNT);

    return ESP_OK;
}

uint32_t buttons_read_raw(void)
{
    uint32_t pressed = 0U;

    for (size_t i = 0U; i < BUTTONS_WIRED_COUNT; i++) {
        /* Active low: pull-up keeps the pin high, pressing connects it to GND */
        if (gpio_get_level(s_buttons[i].gpio) == 0) {
            pressed |= BTN_MASK(s_buttons[i].id);
        }
    }

    return pressed;
}
