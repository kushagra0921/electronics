# RHYTHMKEY wiring

The final microphone amplifier is confirmed as **MAX4466**. Exact physical GPIO assignments were not provided. The example sketch uses the following proposed map only; verify it against the working prototype before wiring or uploading.

| Signal | Example ESP32 GPIO | Status |
| --- | ---: | --- |
| MAX4466 analog OUT | 34 | Reference only; TO CONFIRM |
| OLED SDA | 21 | Reference only; TO CONFIRM |
| OLED SCL | 22 | Reference only; TO CONFIRM |
| Buzzer control | 25 | Reference only; TO CONFIRM |
| MAX4466 VCC / GND | Per module specification | Verify supply range and common ground |
| OLED power | Per display breakout specification | Verify supply and I2C pull-up voltage |

```mermaid
flowchart LR
  M[MAX4466 microphone amplifier] -->|Analog OUT / example GPIO 34| E[ESP32]
  E <-->|I2C / example GPIO 21 and 22| O[OLED]
  E -->|Example GPIO 25| B[Buzzer]
```

## Electrical cautions

- ESP32 ADC inputs must remain within the ESP32 input voltage range. Confirm MAX4466 output swing and bias before connecting.
- Do not assume the OLED I2C pull-ups are 3.3 V; check the breakout board.
- Confirm buzzer current and use a driver transistor if the load exceeds the GPIO capability.
- Use the actual physical pin assignments in the final wiring diagram after inspecting the prototype.
