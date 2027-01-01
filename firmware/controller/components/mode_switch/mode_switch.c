// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "mode_switch.h"

#include "board.h"
#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_rom_sys.h"

static const char *TAG = "mode_switch";

/* Time for the internal pull-up to charge the pin before the first read */
#define MODE_SWITCH_SETTLE_US (100U)

static conn_mode_t s_mode = CONN_MODE_BLE;

esp_err_t mode_switch_init(void)
{
    const gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << (uint32_t)BOARD_MODE_SW_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "gpio config failed");

    esp_rom_delay_us(MODE_SWITCH_SETTLE_US);

    /* Switch to GND (low) = BLE, switch open (high, pull-up) = ESP-NOW */
    s_mode = (gpio_get_level(BOARD_MODE_SW_GPIO) == 0) ? CONN_MODE_BLE : CONN_MODE_ESPNOW;

    ESP_LOGI(TAG, "connection mode: %s", mode_switch_name(s_mode));

    return ESP_OK;
}

conn_mode_t mode_switch_get(void)
{
    return s_mode;
}

const char *mode_switch_name(conn_mode_t mode)
{
    const char *name;

    switch (mode) {
        case CONN_MODE_BLE:
            name = "BLE";
            break;
        case CONN_MODE_ESPNOW:
            name = "ESP-NOW";
            break;
        default:
            name = "unknown";
            break;
    }

    return name;
}
