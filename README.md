# MomCare — Pregnancy Monitoring System

MomCare is a pregnancy-monitoring project developed for the MEDNEXUS Hackathon 2026. The design uses a wearable belt and a separate hub to bring together readings from multiple sensors.

## System architecture

The design is divided into two modules.

### Belt module
The wearable belt is planned to contain:
- **AD8232** — ECG sensor module
- **MAX30102** — pulse oximeter and heart-rate sensor
- **DS18B20** — temperature sensor
- **FSR402 force-sensitive resistors** — four sensors
- **MPU6050** — motion sensor (accelerometer and gyroscope)

### Hub module
The hub is planned to contain:
- **ESP32** — main controller
- **OLED display** — local display
- **Buzzer** — audible indication
- **LED** — visual indication
- **Humidity sensor** — environmental sensing

GPS was removed from the project design.

## Intended approach

The belt module groups the wearable sensors, while the hub contains the controller and user-indication components. The exact data-transfer method, signal-processing logic, alert conditions and sensor thresholds have not yet been documented here.

## Project status

This repository records the project design and its documentation. The implementation and validation status of individual features has not been confirmed in this README. Hardware connections, firmware details and test results will be added after they are verified.

## Documentation

- [System architecture](docs/system-architecture.md)
- [Hardware components](docs/hardware-components.md)
- [Pin connections](docs/pin-connections.md)
- [Working principle](docs/working-principle.md)
- [Software design](docs/software-design.md)
- [Testing and validation](docs/testing-and-validation.md)
- [Development plan](docs/development-plan.md)

## Project information

- **Project:** MomCare — Pregnancy Monitoring System
- **Event:** MEDNEXUS Hackathon 2026
