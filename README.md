# Electronics

Documentation and reconstructed firmware for three physically built ESP32 embedded systems.

This repository separates the hardware projects into individual folders. The physical builds are user-confirmed; the firmware in this repository is a **new reconstruction** from the available hardware and behaviour notes. It is not recovered original source code.

## Projects

| Project | Physical build status | Firmware status |
| --- | --- | --- |
| [ESP32 Smart Security and Intrusion Detection](./esp32-smart-security/) | Physically built; hardware and GPIO assignments documented | Reconstructed baseline; distance thresholds and some module details require confirmation |
| [Distributed Wireless Sensor Surveillance](./distributed-wireless-sensor/) | Physically built; ESP32 + NRF24L01 PA+LNA architecture documented | Reconstructed node/central examples; physical pin map, node count and radio settings require confirmation |
| [RHYTHMKEY](./rhythmkey/) | Working physical prototype; MAX4466 final hardware confirmed | Reconstructed signal-processing pipeline; rhythm template and authentication tolerances require confirmation |

## Repository layout

```text
electronics/
├── README.md
├── esp32-smart-security/
│   ├── README.md
│   ├── src/
│   └── docs/
├── distributed-wireless-sensor/
│   ├── README.md
│   ├── sensor-node/
│   │   └── src/
│   ├── central-node/
│   │   └── src/
│   └── docs/
└── rhythmkey/
    ├── README.md
    ├── src/
    └── docs/
```

## Accuracy and evidence policy

- "Physically built" describes the hardware projects as confirmed by the owner; it does not imply that every source file in this repository was used in those original builds.
- Reconstructed firmware is labelled as such. No claim is made that the original firmware was recovered.
- Unknown pin assignments are labelled **TO CONFIRM**. Any reference wiring shown for the wireless and RHYTHMKEY projects is a proposed bring-up map, not a record of the physical wiring.
- No wireless range, packet-delivery rate, node count, sensor calibration, response time, authentication success rate or rhythm tolerance is claimed without measurements.
- The Smart Security distance thresholds are commissioning defaults in the reconstructed code, not confirmed original settings.
- The RHYTHMKEY signal-processing stages follow the supplied specifications. The rhythm template and acceptance policy remain unconfirmed; peak detection alone is not authentication.

## General safety

- ESP32 GPIOs are 3.3 V logic and are not 5 V tolerant.
- Check every module's supply voltage and signal levels before connecting it.
- Use a regulated supply appropriate for the modules, common ground where required, and current-limiting/level-shifting components where documented.
- Verify pin maps against the actual assembled hardware before powering the system.

## Build status

The documentation and reconstructed examples are a reproducible starting point. They still require comparison against the physical wiring and bench validation before being described as the exact firmware of the original prototypes.
