# RHYTHMKEY — Rhythm-Based Access Control

<badge>Working physical prototype: confirmed by owner</badge>

RHYTHMKEY is a working physical prototype built around an ESP32 and a **MAX4466 microphone amplifier** (confirmed final microphone hardware), with an OLED and buzzer.

The available project specification documents this signal-processing pipeline:

1. 4 kHz ADC sampling
2. 12-bit ADC readings
3. DC offset removal
4. Full-wave rectification
5. 16-sample moving-average filtering
6. Adaptive thresholding
7. Peak detection
8. 220 ms refractory interval

The source code was not available. `src/main.cpp` is a new reconstruction of the documented signal-processing stages, not recovered original firmware.

## Hardware

- ESP32
- MAX4466 microphone amplifier
- OLED display (exact controller and I2C address: TO CONFIRM)
- Buzzer (driver/polarity: TO CONFIRM)

## Signal processing

See [docs/signal-processing.md](./docs/signal-processing.md). The reconstructed sketch detects acoustic peaks and displays feedback. It does **not** claim to reproduce the original rhythm-matching or access-authorization policy.

## Important unknowns

- Exact microphone, OLED and buzzer GPIO wiring: TO CONFIRM.
- Rhythm template / expected beat sequence: TO CONFIRM.
- Allowed inter-beat timing tolerance: TO CONFIRM.
- Number of beats and enrollment procedure: TO CONFIRM.
- Authentication success rate and false-accept / false-reject rates: NOT MEASURED / NOT CLAIMED.

A peak detector is only one stage of an access-control system. Do not describe this reconstruction as complete authentication until the actual rhythm matcher and its acceptance rules are confirmed and tested.

## Reference pin map — NOT confirmed physical wiring

The example source uses GPIO 34 for the MAX4466 analog output, GPIO 21/22 for I2C and GPIO 25 for the buzzer. These are proposed defaults for code bring-up only. Change them to match the actual assembled prototype.

## Build

1. Install Arduino IDE and the ESP32 board package.
2. Install **Adafruit GFX Library** and **Adafruit SSD1306**.
3. Confirm the OLED controller/address and all physical GPIO assignments.
4. Set the sample-processing tuning constants after observing the actual ADC signal.
5. Compile and upload the reconstructed sketch.
6. Inspect serial output and OLED peak indications.
7. Document the real rhythm template and repeatable test procedure before implementing access decisions.

No authentication accuracy, interval tolerance or acoustic-noise robustness is claimed.
