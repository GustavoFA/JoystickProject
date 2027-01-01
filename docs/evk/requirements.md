# EVK requirements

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
- **Pins:** red, green and blue on GPIO 25, 26 and 27 (see `board.h`).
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

- **Pin:** GPIO 33. Waking from deep sleep only works on RTC-capable GPIOs.
- **After waking up**, the button is ignored until it is released once, so the press that woke
  the controller does not count toward turning it off again.
- **Deep sleep is not a true power-off.** On the EVK (ESP32 DevKit), the voltage regulator and the
  USB-serial chip still draw power. A real on/off for the final controller needs a power-latch
  circuit on the PV board.
