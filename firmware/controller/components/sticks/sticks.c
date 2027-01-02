// SPDX-FileCopyrightText: 2026 Gustavo Freitas
// SPDX-License-Identifier: MIT

#include "sticks.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "board.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_rom_sys.h"

static const char *TAG = "sticks";

#define STICKS_RAW_MAX (4095) /* 12-bit ADC */

/* Center calibration at boot */
#define STICKS_CAL_SAMPLES  (32U)
#define STICKS_CAL_DELAY_US (1000U)
#define STICKS_CAL_WARN     (600) /* Warn if the center is this far from mid-scale (stick touched?) */

/* Filter: exponential moving average, new = old + (raw - old) / 2^STICKS_FILTER_SHIFT */
#define STICKS_FILTER_SHIFT (2)
#define STICKS_FILTER_FRAC  (4) /* Filter keeps 4 fractional bits for precision */

/* Deadzone around the center, in output units (about 8% of full scale) */
#define STICKS_DEADZONE (2600)

typedef enum { AXIS_X = 0, AXIS_Y, AXIS_COUNT } axis_id_t;

/**
 * @brief Configuration of one axis.
 *
 * raw_min / raw_max: raw ADC values at the ends of the travel. Measure them on each module
 * (see sticks_read_raw()), since potentiometer modules rarely use the full 0..4095 range.
 */
typedef struct {
    gpio_num_t gpio;
    bool invert; /* Flip the direction if the module is mounted the other way */
    int raw_min;
    int raw_max;
} axis_cfg_t;

typedef struct {
    bool wired;
    axis_cfg_t axis[AXIS_COUNT];
} stick_cfg_t;

/* Wired sticks. TODO: replace raw_min / raw_max with the values measured on the module. */
static const stick_cfg_t s_cfg[STICK_COUNT] = {
    [STICK_LEFT] =
        {
            .wired = true,
            .axis =
                {
                    [AXIS_X] = {.gpio = BOARD_STICK_L_X_GPIO, .invert = false, .raw_min = 0, .raw_max = STICKS_RAW_MAX},
                    [AXIS_Y] = {.gpio = BOARD_STICK_L_Y_GPIO, .invert = false, .raw_min = 0, .raw_max = STICKS_RAW_MAX},
                },
        },
    [STICK_RIGHT] = {.wired = false},
};

typedef struct {
    adc_channel_t channel;
    int center;       /* Raw value at rest, measured at boot */
    int32_t filtered; /* Filtered raw value, with STICKS_FILTER_FRAC fractional bits */
} axis_state_t;

static adc_oneshot_unit_handle_t s_adc = NULL;
static axis_state_t s_state[STICK_COUNT][AXIS_COUNT];

static esp_err_t read_axis_raw(const axis_state_t *state, int *raw)
{
    return adc_oneshot_read(s_adc, state->channel, raw);
}

/**
 * @brief Average a few samples of an axis to find its resting position.
 */
static esp_err_t calibrate_center(axis_state_t *state)
{
    int32_t sum = 0;

    for (uint32_t i = 0U; i < STICKS_CAL_SAMPLES; i++) {
        int raw = 0;

        ESP_RETURN_ON_ERROR(read_axis_raw(state, &raw), TAG, "read failed");
        sum += raw;
        esp_rom_delay_us(STICKS_CAL_DELAY_US);
    }

    state->center = (int)(sum / (int32_t)STICKS_CAL_SAMPLES);
    state->filtered = (int32_t)state->center << STICKS_FILTER_FRAC;

    return ESP_OK;
}

static int32_t clamp(int32_t value, int32_t min, int32_t max)
{
    int32_t result = value;

    if (result < min) {
        result = min;
    } else if (result > max) {
        result = max;
    } else {
        /* Within range */
    }

    return result;
}

/**
 * @brief Convert a filtered raw value to -STICKS_AXIS_MAX..+STICKS_AXIS_MAX, with deadzone.
 */
static int16_t scale_axis(const axis_cfg_t *cfg, const axis_state_t *state)
{
    const int32_t value = state->filtered >> STICKS_FILTER_FRAC;
    const int32_t offset = value - (int32_t)state->center;
    int32_t span;
    int32_t out;

    /* Each side of the center is scaled separately, since the center is rarely at mid-travel */
    if (offset >= 0) {
        span = (int32_t)cfg->raw_max - (int32_t)state->center;
    } else {
        span = (int32_t)state->center - (int32_t)cfg->raw_min;
    }

    out = (span > 0) ? ((offset * STICKS_AXIS_MAX) / span) : 0;
    out = clamp(out, -STICKS_AXIS_MAX, STICKS_AXIS_MAX);

    /* Deadzone: zero near the center, then rescale so the output still starts from 0 (no jump) */
    if ((out > -STICKS_DEADZONE) && (out < STICKS_DEADZONE)) {
        out = 0;
    } else if (out > 0) {
        out = ((out - STICKS_DEADZONE) * STICKS_AXIS_MAX) / (STICKS_AXIS_MAX - STICKS_DEADZONE);
    } else {
        out = ((out + STICKS_DEADZONE) * STICKS_AXIS_MAX) / (STICKS_AXIS_MAX - STICKS_DEADZONE);
    }

    if (cfg->invert) {
        out = -out;
    }

    return (int16_t)out;
}

esp_err_t sticks_init(void)
{
    const adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = ADC_UNIT_1,
    };
    const adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = ADC_ATTEN_DB_12, /* Full 0..~3.1 V range */
        .bitwidth = ADC_BITWIDTH_12,
    };

    ESP_RETURN_ON_ERROR(adc_oneshot_new_unit(&unit_cfg, &s_adc), TAG, "ADC unit init failed");

    for (uint32_t stick = 0U; stick < (uint32_t)STICK_COUNT; stick++) {
        if (!s_cfg[stick].wired) {
            continue;
        }

        for (uint32_t axis = 0U; axis < (uint32_t)AXIS_COUNT; axis++) {
            const axis_cfg_t *cfg = &s_cfg[stick].axis[axis];
            axis_state_t *state = &s_state[stick][axis];
            adc_unit_t unit;

            ESP_RETURN_ON_ERROR(adc_oneshot_io_to_channel((int)cfg->gpio, &unit, &state->channel), TAG,
                                "GPIO %d is not an ADC pin", (int)cfg->gpio);
            ESP_RETURN_ON_FALSE(unit == ADC_UNIT_1, ESP_ERR_INVALID_ARG, TAG, "GPIO %d is not on ADC1", (int)cfg->gpio);
            ESP_RETURN_ON_ERROR(adc_oneshot_config_channel(s_adc, state->channel, &chan_cfg), TAG,
                                "channel config failed");
            ESP_RETURN_ON_ERROR(calibrate_center(state), TAG, "center calibration failed");

            if ((state->center < ((STICKS_RAW_MAX / 2) - STICKS_CAL_WARN)) ||
                (state->center > ((STICKS_RAW_MAX / 2) + STICKS_CAL_WARN))) {
                ESP_LOGW(TAG, "stick %lu axis %lu: center %d is far from mid-scale (touched during boot?)",
                         (unsigned long)stick, (unsigned long)axis, state->center);
            }

            ESP_LOGI(TAG, "stick %lu axis %lu: GPIO %d, center %d", (unsigned long)stick, (unsigned long)axis,
                     (int)cfg->gpio, state->center);
        }
    }

    return ESP_OK;
}

esp_err_t sticks_read(stick_id_t id, stick_pos_t *out)
{
    ESP_RETURN_ON_FALSE(out != NULL, ESP_ERR_INVALID_ARG, TAG, "out is NULL");

    out->x = 0;
    out->y = 0;

    ESP_RETURN_ON_FALSE(id < STICK_COUNT, ESP_ERR_INVALID_ARG, TAG, "invalid stick %d", (int)id);

    if (!s_cfg[id].wired) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    int16_t values[AXIS_COUNT] = {0, 0};

    for (uint32_t axis = 0U; axis < (uint32_t)AXIS_COUNT; axis++) {
        axis_state_t *state = &s_state[id][axis];
        int raw = 0;

        ESP_RETURN_ON_ERROR(read_axis_raw(state, &raw), TAG, "read failed");

        state->filtered += (((int32_t)raw << STICKS_FILTER_FRAC) - state->filtered) >> STICKS_FILTER_SHIFT;
        values[axis] = scale_axis(&s_cfg[id].axis[axis], state);
    }

    out->x = values[AXIS_X];
    out->y = values[AXIS_Y];

    return ESP_OK;
}

esp_err_t sticks_read_raw(stick_id_t id, stick_raw_t *out)
{
    ESP_RETURN_ON_FALSE(out != NULL, ESP_ERR_INVALID_ARG, TAG, "out is NULL");
    ESP_RETURN_ON_FALSE(id < STICK_COUNT, ESP_ERR_INVALID_ARG, TAG, "invalid stick %d", (int)id);

    if (!s_cfg[id].wired) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    ESP_RETURN_ON_ERROR(read_axis_raw(&s_state[id][AXIS_X], &out->x), TAG, "read failed");
    ESP_RETURN_ON_ERROR(read_axis_raw(&s_state[id][AXIS_Y], &out->y), TAG, "read failed");

    return ESP_OK;
}
