# NRF24L01 radio configuration and packet format

The physical project uses NRF24L01 PA+LNA modules. The reconstructed sketches use the Arduino **RF24** library and a fixed-size C++ payload structure. This is not ESP-NOW.

## Example packet

| Field | Type | Meaning |
| --- | --- | --- |
| nodeId | uint8_t | Configured identifier for the transmitting node |
| sequence | uint32_t | Incrementing packet counter for that node |
| temperatureC | float | DHT22 temperature in Celsius, when valid |
| humidityPercent | float | DHT22 relative humidity, when valid |
| mq2RawAdc | uint16_t | Raw ESP32 ADC reading; not ppm |
| pirDetected | uint8_t | 1 when PIR input is HIGH, otherwise 0 |
| dhtValid | uint8_t | 1 when both DHT22 values are valid |

## Reconstructed example radio settings

The example sketches currently share these settings so the two example endpoints can communicate during bring-up:

- Address: `0xF0F0F0E1LL`
- Channel: 108
- Data rate: 1 Mbps
- PA level: RF24_PA_LOW for conservative initial testing
- Acknowledgement/retry configuration: transmitter uses RF24 retry settings

These are new example firmware settings, not verified settings from the physical prototype. Confirm that the channel is permitted for the deployment region and test with the actual modules.

## Multi-node expansion

- Assign each sensor node a unique `NODE_ID`.
- The current receiver example listens on one address and displays each received packet; it does not implement a complete multi-pipe polling or collision-avoidance scheme.
- If multiple transmitters share one address, coordinate transmissions or extend the receiver/addressing plan before claiming reliable multi-node operation.
- Preserve the sequence number in logs to help identify repeated or missing sequence values during a measured test. Do not convert a short log into a packet-delivery percentage without a defined test window and denominator.
