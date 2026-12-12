# Smart Security wiring

The GPIO assignments in this table were supplied and confirmed by the project owner.

| Module signal | Connect to |
| --- | --- |
| HC-SR04 TRIG | ESP32 GPIO 27 |
| HC-SR04 ECHO | ESP32 GPIO 34 **through a divider / level shifter** |
| SSD1306 SDA | ESP32 GPIO 25 |
| SSD1306 SCL | ESP32 GPIO 26 |
| Active buzzer signal | ESP32 GPIO 33 |
| Emergency push button | ESP32 GPIO 32 to GND; firmware uses INPUT_PULLUP |
| Module grounds | Common GND, where required |

## Block diagram

```mermaid
flowchart LR
  U[HC-SR04 ultrasonic sensor] -->|TRIG 27 / ECHO 34 via level shift| E[ESP32-WROOM-32]
  E -->|SDA 25 / SCL 26| O[SSD1306 OLED]
  E -->|GPIO 33| B[Active buzzer]
  S[Emergency button] -->|GPIO 32| E
```

## Electrical cautions

1. ESP32 GPIOs are 3.3 V logic and are not 5 V tolerant.
2. HC-SR04 modules commonly drive ECHO at 5 V. A resistor divider or logic-level shifter is mandatory before GPIO 34.
3. Check the actual HC-SR04 and OLED supply requirements. Do not assume every breakout board accepts the same voltage.
4. The buzzer module's input polarity and current requirements must be checked. Do not drive a high-current load directly from a GPIO.
5. OLED address `0x3C` is a code default; confirm the actual address.

## Not yet confirmed

- Resistor-divider values used in the physical build.
- Actual OLED I2C address.
- Buzzer module polarity and driver circuit.
- Power source and grounding details.
- Distance thresholds used in the original prototype.
