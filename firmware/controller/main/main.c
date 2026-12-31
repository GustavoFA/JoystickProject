// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include <stddef.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "leds.h"

static const char *TAG = "main";

/* Temporary test: cycle through all LED states. Remove once the LED driver is validated. */
#define TEST_STATE_PERIOD_MS (3000U)

void app_main(void)
{
    static const led_state_t test_states[] = {
        LED_STATE_POWER_ON, LED_STATE_NOT_CONNECTED, LED_STATE_CONNECTED, LED_STATE_LOW_BATTERY, LED_STATE_CHARGING,
    };
    static const char *const test_names[] = {
        "POWER_ON", "NOT_CONNECTED", "CONNECTED", "LOW_BATTERY", "CHARGING",
    };
    const size_t test_count = sizeof(test_states) / sizeof(test_states[0]);
    size_t index = 0U;

    ESP_ERROR_CHECK(leds_init());

    for (;;) {
        ESP_LOGI(TAG, "LED state: %s", test_names[index]);
        leds_set(test_states[index]);
        index = (index + 1U) % test_count;
        vTaskDelay(pdMS_TO_TICKS(TEST_STATE_PERIOD_MS));
    }
}
