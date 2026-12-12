# ESP32 Smart Security and Intrusion Detection

**Physical build: confirmed by owner**

A physically built ESP32-WROOM-32 intrusion-detection prototype using an HC-SR04 ultrasonic sensor, SSD1306 OLED, active buzzer and emergency-stop button. The interface represents three distance zones: SAFE, ALERT and THREAT.

The firmware in `src/main.cpp` is a **reconstruction**, not recovered original source code. The GPIO assignments below are owner-confirmed. The exact distance thresholds were not supplied and must be calibrated for the assembled prototype.

## Confirmed hardware and GPIO

| Function | Component | ESP32 GPIO |
| --- | --- | ---: |
| Ultrasonic trigger | HC-SR04 TRIG | 27 |
| Ultrasonic echo | HC-SR04 ECHO | 34 |
| OLED SDA | SSD1306 I2C | 25 |
| OLED SCL | SSD1306 I2C | 26 |
| Alarm | Active buzzer | 33 |
| Emergency button | Push button | 32 |

OLED I2C address is set to `0x3C` as a common starting configuration; confirm the address of the actual display.

## Important electrical note

The HC-SR04 ECHO output is commonly 5 V. ESP32 GPIOs are not 5 V tolerant. Use a resistor divider or a suitable logic-level shifter between ECHO and GPIO 34. Do not connect a 5 V ECHO signal directly to the ESP32.

## Wiring diagram

See [docs/wiring.md](./docs/wiring.md). The GPIO numbers in that diagram are the confirmed assignments supplied for this project.

## Firmware

- `src/main.cpp` — reconstructed zone monitor, OLED status and buzzer pattern.
- The code's ALERT and THREAT distances are commissioning defaults, not verified values from the original build.
- The emergency button is implemented as a debounced software restart trigger, based on the earlier requirement that it reset the system. Confirm that this matches the physical button wiring before use.

## Build

1. Install Arduino IDE 2.x and the ESP32 board package.
2. Install libraries: **Adafruit GFX Library** and **Adafruit SSD1306**.
3. Select an ESP32-WROOM-32 / ESP32 Dev Module board and the correct serial port.
4. Copy the contents of `src/main.cpp` into an Arduino sketch named `esp32-smart-security.ino`.
5. Verify the OLED address and buzzer polarity in the source.
6. Set the commissioning distances to values measured and approved for the actual installation.
7. Compile, upload and verify each zone with a safe test target.

## Validation checklist

- [ ] Confirm OLED I2C address.
- [ ] Confirm active-buzzer polarity and supply.
- [ ] Confirm emergency-button restart behavior.
- [ ] Measure and set ALERT / THREAT distances; record the method and values.
- [ ] Verify ECHO level shifting before connecting the sensor.
- [ ] Record real test results in `docs/validation.md`.

No detection accuracy, response-time or range measurements are claimed here.
