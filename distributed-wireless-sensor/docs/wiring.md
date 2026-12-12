# Distributed Wireless Sensor wiring

**Important:** exact physical GPIO assignments were not supplied. The code contains a proposed reference map for a starting point only. Verify it against the assembled sensor and central boards before connecting or uploading.

## Reference sensor-node pin map (TO CONFIRM)

| Signal | Example ESP32 GPIO | Notes |
| --- | ---: | --- |
| NRF24 CE | 4 | Reference only |
| NRF24 CSN | 5 | Reference only |
| NRF24 SCK | 18 | ESP32 default VSPI reference |
| NRF24 MISO | 19 | ESP32 default VSPI reference |
| NRF24 MOSI | 23 | ESP32 default VSPI reference |
| DHT22 DATA | 16 | Reference only |
| MQ-2 analog output | 34 | Reference only; check voltage range |
| PIR output | 27 | Reference only |

## Reference central-node pin map (TO CONFIRM)

| Signal | Example ESP32 GPIO | Notes |
| --- | ---: | --- |
| NRF24 CE | 4 | Reference only |
| NRF24 CSN | 5 | Reference only |
| NRF24 SCK / MISO / MOSI | 18 / 19 / 23 | Default VSPI reference |
| LCD SDA / SCL | 21 / 22 | Reference only |
| Buzzer control | 25 | Reference only |
| LCD I2C address | 0x27 | Confirm with I2C scanner |

## Wiring block diagram

```mermaid
flowchart LR
  subgraph Sensor
    D[DHT22] --> E1[ESP32 sensor node]
    M[MQ-2 module] --> E1
    P[PIR sensor] --> E1
    E1 <-->|SPI + CE/CSN| R1[NRF24L01 PA+LNA]
  end
  R1 -. 2.4 GHz RF .-> R2[NRF24L01 PA+LNA]
  subgraph Central
    R2 <-->|SPI + CE/CSN| E2[ESP32 central]
    E2 --> LCD[16x2 I2C LCD]
    E2 --> BUZ[Buzzer]
  end
```

## Power and signal cautions

- NRF24L01 PA+LNA modules need a stable 3.3 V rail. Check the exact module current requirement; use a suitable regulated supply and local decoupling. Never connect the radio to 5 V.
- MQ-2 breakout modules are often powered from 5 V. Measure or verify the analog output range before connecting to an ESP32 ADC. Use a suitable divider or level shifter if needed.
- Confirm whether the PIR output is 3.3 V-compatible.
- Confirm the DHT22 breakout's pull-up and supply requirements.
- LCD I2C backpack supply and pull-up voltage must be checked. Do not allow 5 V I2C pull-ups to drive ESP32 pins directly.
- Connect grounds appropriately between each node's modules and its ESP32.

Record the actual physical pin map here after checking the assembled boards.
