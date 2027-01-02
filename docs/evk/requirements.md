# EVK requirements

## Pin map

The firmware (`board.h`) still uses the breadboard pins. Update it to the PCB pins before running it on the PCB.

| Function | Breadboard (current firmware) | PCB rev 0.1 |
|---|---|---|
| Status LED R, G, B | GPIO 25, 26, 27 | GPIO 25, 26, 27 |
| Power button | GPIO 33 | GPIO 4 |
| Left stick X, Y | GPIO 34, 35 | GPIO 32, 33 |
| Right stick X, Y | GPIO 32, 36 (not wired yet) | GPIO 34, 35 |
| Left stick click (`BTN_L3`) | GPIO 18 | 74HC165 |
| Triggers L2, R2 | - | GPIO 36, 39 |
| 74HC165 clock, data, latch | - | GPIO 18, 19, 23 |
| Mode switch | - | GPIO 13 |

`-` means that no breadboard pin is defined.

> Do not run the breadboard firmware on the PCB: GPIO 33 is the power button on the breadboard but the
> left stick Y axis on the PCB, so moving the stick could put the controller into deep sleep.

## Status LED

The EVK has one RGB LED (common cathode) used to show the controller state.

| State | Color | Pattern | Timing |
|---|---|---|---|
| `LED_STATE_POWER_ON` | Green | Solid | - |
| `LED_STATE_NOT_CONNECTED` | Blue | Blinking (forever) | 500 ms on / 500 ms off |
| `LED_STATE_CONNECTED` | Blue, then green | 3 fast blinks, then solid green | 150 ms on / 150 ms off |
| `LED_STATE_LOW_BATTERY` | Green | Blinking (forever) | 150 ms on / 150 ms off |
| `LED_STATE_CHARGING` | Red | Solid | - |
| `LED_STATE_OFF` | - | Off | - |

### Notes

- **Implementation:** the patterns are defined in the `s_patterns` table in
  `firmware/controller/components/leds/leds.c`. Keep this table and the code in sync.
- **Brightness:** limited to 64/255 of full duty (`LEDS_MAX_BRIGHTNESS`), since the LED is high-brightness.
- **Pins:** red, green and blue on GPIO 25, 26 and 27 (see `board.h`), the same on the breadboard and the PCB.
- **Common pin (PCB):** jumper JP1 selects the LED type. Put it on pins 1-2 (GND) for the common cathode LED.
- **Priority:** not implemented yet. The last state set is the one shown.
  When several states can be true at once (e.g. connected and low battery),
  the priority order still has to be defined.
- **Hardware not on the EVK yet:** `LOW_BATTERY` and `CHARGING` need a battery,
  a charger and voltage measurement. For now they are tested by forcing the state in firmware.

## Power button

| Action | Behavior |
|---|---|
| Hold for 2 s (while on) | LED off, then deep sleep once the button is released |
| Press (while in deep sleep) | Wakes the chip, which boots normally |

### Notes

- **Pin:** GPIO 33 on the breadboard, GPIO 4 on the PCB. Waking from deep sleep only works on RTC-capable GPIOs.
- **After waking up**, the button is ignored until it is released once, so the press that woke
  the controller does not count toward turning it off again.
- **Deep sleep is not a true power-off.** On the EVK (ESP32 DevKit), the voltage regulator and the
  USB-serial chip still draw power. A real on/off for the final controller needs a power-latch
  circuit on the PV board.

## Analog sticks

| Item | Value |
|---|---|
| Breadboard pins (left stick) | X = GPIO 34, Y = GPIO 35 (ADC1) |
| Breadboard pins (right stick, not wired yet) | X = GPIO 32, Y = GPIO 36 (ADC1) |
| PCB pins (left stick) | X = GPIO 32, Y = GPIO 33 (ADC1) |
| PCB pins (right stick) | X = GPIO 34, Y = GPIO 35 (ADC1) |
| Breadboard stick click (left, `BTN_L3`) | SW pin on GPIO 18 (to GND when pressed, internal pull-up) |
| PCB stick clicks (L3, R3) | Read through the 74HC165 shift registers |
| Supply | 3.3 V (the ESP32 ADC does not read above ~3.1 V) |
| Output range | -32767 to +32767 per axis, 0 = center (+x = right, +y = up) |
| Center | Measured at boot (sticks must not be touched during boot) |
| Deadzone | About 8% of full scale |
| Filter | Exponential moving average (1/4 of each new sample) |

### Notes

- **ADC1 only:** ADC2 cannot be read while Wi-Fi/ESP-NOW or BLE is active.
- **Range per module:** potentiometer modules rarely reach 0 and 4095. The real `raw_min` / `raw_max`
  of each axis are measured with `INPUT_LOG_STICK_RAW` and set in `s_cfg` in `sticks.c`.
- The EVK currently uses potentiometer modules. Hall-effect sensors are the goal for the PV.

## Triggers (PCB)

| Item | Value |
|---|---|
| Type | Rotary potentiometers, 10k linear |
| Pins | L2 = GPIO 36, R2 = GPIO 39 (ADC1) |
| Supply | 3.3 V |

## Buttons (PCB)

Two chained 74HC165 shift registers read the 14 buttons: A, B, X, Y, direction pad, L1, R1, L3, R3, Pause and Select.
The power button is not on the shift registers.

| Signal | Pin |
|---|---|
| Clock | GPIO 18 |
| Data | GPIO 19 |
| Latch | GPIO 23 |

A bit reads 0 when the button is pressed and 1 when it is released (10k pull-up resistors on the PCB).

## Mode switch (PCB)

Slide switch on GPIO 13, with a 10k pull-up resistor on the PCB.

| Level | Mode |
|---|---|
| 0 | ESP-NOW (via dongle) |
| 1 | BLE |
