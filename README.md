# Nano TFT 3.5" HMI

Arduino Nano driving a 3.5" TFT LCD shield (ILI9486/ILI9488, 8-bit parallel, resistive touch) as a small touch panel.
By TeraTronic Automation.

## Sketches

| Folder | What it does |
|---|---|
| `nano-tft35-test` | Display, touch and SD card check |
| `nano-tft35-touchcal` | Shows four crosses and prints raw touch values over serial for calibration |
| `nano-tft35-buttons` | 5-second intro screen with logos, then a button test panel (START/STOP, three toggles, value -/+) |

## Wiring

See [WIRING.md](WIRING.md). The display needs 15 wires; the SD card pins are optional.

## Build

Board: Arduino Nano (ATmega328P). Libraries: MCUFRIEND_kbv, Adafruit GFX Library, Adafruit BusIO, Adafruit TouchScreen, SD.

```
arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328 nano-tft35-buttons
arduino-cli upload -p COM8 --fqbn arduino:avr:nano:cpu=atmega328 nano-tft35-buttons
```

Touch calibration values in the sketches were measured on one panel in landscape (rotation 1). Run `nano-tft35-touchcal` to get values for another panel.
