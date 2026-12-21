# Wiring

Everything plugs into the ESP32 DevKit (CP2102 USB chip). No soldering needed.

## Water sensor (Grove)

| Grove wire | ESP32 pin | Notes |
|---|---|---|
| SIG (yellow) | GPIO32 (D32) | Analog input (ADC1, so it works with WiFi on) |
| VCC (red) | 3V3 | Use 3.3 V, not 5 V. The ESP32 pins are 3.3 V only. |
| GND (black) | GND | |
| NC (white) | not used | |

## Status LEDs

Each LED: ESP32 pin -> long leg (+) of the LED, short leg (-) -> 1 kΩ resistor -> GND.

| LED | ESP32 pin | Meaning |
|---|---|---|
| Green | GPIO25 (D25) | Dry and wiring OK |
| Yellow | GPIO26 (D26) | Wiring looks loose (or a wiring alert is still open) |
| Red | GPIO27 (D27) | Blinks while water is detected |

All LEDs off means the board has no power or the sketch is not running.

## Breadboard notes

- The ESP32 DevKit is too wide for one breadboard, so it straddles two breadboards placed side by side, one row of pins on each.
- Run one GND jumper from the ESP32 to the breadboard's ground rail and share it between the sensor and all three resistors.
- Keep the sensor wire short and pushed in firmly. A half-seated SIG wire floats and reads like water; the firmware's loose-wire check is there to catch that.
- Lay the sensor flat on the floor, traces facing up, where water would pool first (next to the sump pump, water heater or washer).

![Wiring diagram](../assets/diagram.png)
