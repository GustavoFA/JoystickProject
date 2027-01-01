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
