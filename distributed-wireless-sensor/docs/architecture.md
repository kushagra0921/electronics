# Distributed sensor architecture

The project owner confirms a central-monitoring architecture with ESP32 boards communicating over NRF24L01 PA+LNA modules. The exact number of sensor nodes is not documented here.

```mermaid
flowchart TB
  subgraph N1[Sensor node - ESP32]
    D[DHT22]
    G[MQ-2]
    P[PIR]
    E1[ESP32]
    D --> E1
    G --> E1
    P --> E1
    R1[NRF24L01 PA+LNA]
    E1 <--> R1
  end
  R1 -. NRF24L01 RF link .-> R2[NRF24L01 PA+LNA]
  subgraph C[Central monitoring node - ESP32]
    R2 <--> E2[ESP32]
    E2 --> L[16x2 I2C LCD]
    E2 --> B[Buzzer]
  end
```

The firmware example sends one packet per configured sample interval. Each packet carries a node identifier, sequence number, DHT22 values (when valid), raw MQ-2 ADC counts and PIR state.

Additional physical nodes can use the same transmitter structure with unique node identifiers and a radio addressing plan. The current example does not claim a validated multi-node schedule or collision-free network.
