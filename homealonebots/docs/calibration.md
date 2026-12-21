# Calibration

Readings are 12-bit (0–4095). Each check averages 20 samples and records the **spread** (highest minus lowest sample). When the reading is low, a **tap test** briefly turns on the pin's internal pull-up resistor and reads again.

## Measured values (Dec 2026 prototype)

| Condition | Average | Spread | Tap test |
|---|---|---|---|
| Dry | ~4095 | small | not run |
| Wet | ~200–430 (typically ~400) | under 150 | ~1100 |
| Loose / pulled SIG wire | ~500 | ~1400 | ~4095 |

## Why the tap test works

Water is a real, steady path to ground, so the reading stays low and steady, and the weak pull-up only lifts it to about 1100. A disconnected wire is floating: it picks up noise (big spread) and the pull-up drags it right up to about 4095.

## Rules in the firmware

```
low   = average < WET_BELOW              // WET_BELOW = 2000
loose = low && (spread > 800 || tap > 3800)
wet   = low && !loose
```

- Wet must hold for 3 seconds before the first alert, then repeats every 5 minutes while still wet.
- Loose must hold for 10 seconds before the wiring alert.

## Re-calibrating your own sensor

1. Open Serial Monitor (115200). Each line prints `avg`, `spread` and `tap`.
2. Note the values dry, wet (sensor in water) and with the SIG wire pulled out.
3. Put `WET_BELOW` about halfway between your dry and wet averages, and the loose thresholds between your wet and loose values. They are the constants at the top of the sketch.
