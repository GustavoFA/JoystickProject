// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "power.h"

#include <stdbool.h>
#include <stdint.h>

#include "board.h"
#include "driver/gpio.h"
#include "driver/rtc_io.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_system.h"

static const char *TAG = "power";

#define POWER_WAKE_LEVEL (0) /* Button pressed = low */

static bool s_woke_from_sleep = false;

esp_err_t power_init(void)
{
    s_woke_from_sleep = (esp_reset_reason() == ESP_RST_DEEPSLEEP);

    /* After an ext0 wake-up the pin is still routed to the RTC domain: give it back to the digital GPIO */
    if (s_woke_from_sleep) {
        ESP_RETURN_ON_ERROR(rtc_gpio_deinit(BOARD_BTN_POWER_GPIO), TAG, "rtc gpio deinit failed");
    }

    const gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << (uint32_t)BOARD_BTN_POWER_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "gpio config failed");

    ESP_LOGI(TAG, "boot: %s", s_woke_from_sleep ? "woke up by power button" : "power on / reset");

    return ESP_OK;
}

bool power_button_is_pressed(void)
{
    return (gpio_get_level(BOARD_BTN_POWER_GPIO) == 0);
}

bool power_woke_from_sleep(void)
{
    return s_woke_from_sleep;
}

void power_enter_deep_sleep(void)
{
    /* Keep the pull-up active during deep sleep (RTC domain), so the pin stays high until pressed */
    if ((rtc_gpio_pullup_en(BOARD_BTN_POWER_GPIO) != ESP_OK) ||
        (rtc_gpio_pulldown_dis(BOARD_BTN_POWER_GPIO) != ESP_OK)) {
        ESP_LOGE(TAG, "failed to configure RTC pull-up");
    }

    if (esp_sleep_enable_ext0_wakeup(BOARD_BTN_POWER_GPIO, POWER_WAKE_LEVEL) != ESP_OK) {
        ESP_LOGE(TAG, "failed to enable wake-up on the power button");
    }

    ESP_LOGI(TAG, "entering deep sleep");

    esp_deep_sleep_start();
}
