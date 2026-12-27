# MomCare — Pregnancy Monitoring System

MomCare is a pregnancy-monitoring prototype developed for the MEDNEXUS Hackathon 2026. It uses a wearable belt and a separate hub. The supplied firmware implements sensor acquisition on the belt and local reception, display and alerts on the hub.

## System architecture

### Belt module
The belt firmware reads:
- AD8232 ECG signal and lead-off indicators
- MAX30102 red and infrared values, with a basic beat-derived BPM estimate
- DS18B20 contact-temperature reading
- Four FSR402 analog readings
- MPU6050 accelerometer and gyroscope data

The belt connects to the hub's Wi-Fi access point and sends readings through HTTP GET requests.

### Hub module
The hub firmware:
- Creates the `MomCareHub` Wi-Fi access point
- Receives belt readings at `/data`
- Displays selected readings on a 128×64 SSD1306 OLED
- Reads humidity from a DHT11
- Parses GPS data using TinyGPSPlus
- Activates the buzzer and LED when an ECG lead-off condition is reported and the belt data is not stale

## Repository contents

- [Firmware](firmware/README.txt)
- [System architecture](docs/system-architecture.md)
- [Hardware components](docs/hardware-components.md)
- [Pin connections](docs/pin-connections.md)
- [Working principle](docs/working-principle.md)
- [Software design](docs/software-design.md)
- [Testing and validation](docs/testing-and-validation.md)
- [Development plan](docs/development-plan.md)

## Implementation notes

The firmware pack includes the integrated belt and hub sketches plus individual sensor/peripheral test sketches. The firmware source uses ESP32 DevKit V1 / ESP32-WROOM-32 as an assumption to verify against the physical boards.

Firebase Realtime Database code is present in the hub sketch but disabled by default (`FIREBASE_ENABLED 0`). The current hub setup starts Wi-Fi AP mode only; Firebase upload requires additional station/AP+STA network configuration and valid project credentials.

## Limitations and safety

The BPM value is a basic estimate from beat detection, not a medically validated heart-rate result. MAX30102 raw red/IR values are transmitted, but the supplied code does not calculate SpO₂. FSR values are raw ADC readings, not validated fetal movement counts. DS18B20 reports contact temperature, not core body temperature. AD8232 output is raw ECG data, not a diagnosis.

MomCare is a prototype, not a medical diagnostic device. Do not use it for clinical decisions. Follow the electrical isolation precautions in the firmware README whenever ECG electrodes are attached.
