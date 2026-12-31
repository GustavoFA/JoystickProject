# Coding style

## Formatting

C code follows the [ESP-IDF code style](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/contribute/style-guide.html),
enforced by the `.clang-format` file at the repository root.

- 4 spaces, no tabs, 120 columns
- `snake_case` for functions and variables, `UPPER_CASE` for macros and enum values
- Function braces on a new line, control statement braces on the same line
- Braces are always used, even for single-line blocks

## Coding rules

The code follows **BARR-C:2018** (Embedded C Coding Standard). **MISRA C** is used as a
reference and checked with cppcheck (see below). Full MISRA compliance is not a goal,
since ESP-IDF itself is not MISRA-compliant.

| Rule | Example |
|---|---|
| Module prefix on every public name | `buttons_init()`, `status_led_set()` |
| `static` for everything internal to a file | `static uint32_t s_state;` |
| Fixed-width integer types | `uint8_t`, `int16_t` |
| No magic numbers | `#define DEBOUNCE_MS (20U)` |
| Functions that can fail return `esp_err_t` | `ESP_ERROR_CHECK(buttons_init());` |
| No dynamic allocation after initialization | Tasks and queues are created at boot |
| `const` wherever possible | `const button_cfg_t *cfg` |
| States are enums; every `switch` has a `default` | `led_state_t` |
| A header exposes only the module's public API | Private details stay in the `.c` file |
| Logging uses `ESP_LOGx` with a per-file `TAG` | `static const char *TAG = "buttons";` |
| Pin numbers only in `board.h` | `BOARD_LED_R_GPIO` |

## Headers

- `#pragma once` and `extern "C"` guards
- SPDX copyright and license lines at the top of every file
- Public functions documented with Doxygen comments (`@brief`, `@param`, `@return`)

## Checks

| Check | How |
|---|---|
| Compiler warnings | `-Wall -Wextra -Werror` in every project component |
| Formatting | clang-format, run by pre-commit on each commit |
| Static analysis | `cppcheck --addon=misra` (see [development.md](development.md)) |
