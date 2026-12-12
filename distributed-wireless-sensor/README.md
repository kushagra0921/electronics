# Distributed Wireless Sensor Surveillance System

**Physical build: confirmed by owner**

A physically built central-monitoring sensor system using ESP32 boards and **NRF24L01 PA+LNA radio modules**. The supplied hardware list includes DHT22 temperature/humidity, MQ-2 gas/smoke sensing, PIR motion detection, a 16×2 I2C LCD and a buzzer.

**The radio link is NRF24L01 using the RF24 library; it is not ESP-NOW.**

The code here is a new reconstruction. The physical node count, exact wiring, RF channel, radio data rate, packet-delivery performance, wireless range and sensor calibration have not been provided. The sample firmware is a starting point and must be mapped to the actual boards before upload.

## Hardware

- ESP32 boards (exact deployed node count: TO CONFIRM)
- NRF24L01 PA+LNA modules with antennas
- DHT22 temperature/humidity sensor
- MQ-2 gas sensor module
- PIR motion sensor
- 16×2 LCD with I2C backpack at the central monitor
- Buzzer at the central monitor in this reconstructed example (physical placement and alarm logic: TO CONFIRM)

## Architecture

- A sensor node samples its local sensors and transmits a compact RF24 payload.
- The central node receives payloads and displays the latest values.
- The example payload includes node ID, sequence number, DHT22 values (when valid), raw MQ-2 ADC reading and PIR state.
- The reconstructed central example gives a short buzzer indication when a received packet reports PIR activity. This is example behavior, not a claim about the original alarm logic.
- MQ-2 values are raw ADC counts only. They are not calibrated ppm or a certified gas concentration.

See [docs/architecture.md](./docs/architecture.md), [docs/wiring.md](./docs/wiring.md) and [docs/radio-protocol.md](./docs/radio-protocol.md).

## Firmware folders

- `sensor-node/src/main.cpp` — reconstructed sensor transmitter example.
- `central-node/src/main.cpp` — reconstructed RF24 receiver, LCD display and example PIR buzzer indication.

## Reference pin map — NOT confirmed physical wiring

The source uses a proposed ESP32 VSPI mapping for NRF24L01 and example sensor/LCD/buzzer pins so the sketches have a concrete starting point. Confirm every pin against the physical build and edit constants before compiling/uploading. Do not interpret the sample mapping as a record of the original wiring.

## Electrical notes

- NRF24L01 radio modules require a stable 3.3 V supply. PA+LNA variants can draw current bursts beyond what an ESP32 board's 3.3 V regulator can reliably supply. Use a suitable regulated supply and local decoupling as appropriate to the module.
- Never apply 5 V to NRF24L01 supply or signal pins.
- MQ-2 breakout boards are often powered from 5 V and their analog output may exceed the ESP32 ADC input limit. Verify the module output and add a suitable divider/level shifter before connecting it to the ESP32.
- Confirm sensor module voltage and output type before wiring.

## Build

1. Install Arduino IDE and the ESP32 board package.
2. Install **RF24**, **DHT sensor library**, **Adafruit Unified Sensor**, and **LiquidCrystal_I2C** libraries.
3. Confirm and update the reference pin constants in both sketches.
4. Configure the same RF24 address, channel and data rate on transmitter and receiver.
5. Upload the central-node sketch to the central ESP32.
6. Upload the sensor-node sketch to one sensor ESP32, then assign a unique node ID before using additional nodes.
7. Test at short range first and record actual packet reception and sensor readings.

## Evidence policy

No node count, wireless range, packet delivery rate, latency, sensor ppm calibration or successful multi-node result is claimed without measurements.
