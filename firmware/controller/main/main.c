// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "esp_err.h"
#include "esp_log.h"

#include "buttons.h"
#include "input_task.h"
#include "leds.h"
#include "mode_switch.h"
#include "power.h"
#include "sticks.h"

static const char *TAG = "main";

void app_main(void)
{
    ESP_ERROR_CHECK(power_init());
    ESP_ERROR_CHECK(leds_init());
    ESP_ERROR_CHECK(buttons_init());
    ESP_ERROR_CHECK(mode_switch_init());
    ESP_ERROR_CHECK(sticks_init()); /* Do not touch the sticks during boot: center is calibrated here */

    leds_set(LED_STATE_POWER_ON);

    ESP_ERROR_CHECK(input_task_start());

    ESP_LOGI(TAG, "started (mode: %s)", mode_switch_name(mode_switch_get()));
}
