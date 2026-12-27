# Development Plan

This plan separates the supplied implementation from items that still need verification or further development.

## Implemented in the supplied firmware

- Belt-side acquisition for AD8232, four FSR channels, DS18B20, MAX30102 and MPU6050.
- Hub-side Wi-Fi access point and HTTP receiver.
- Belt-to-hub HTTP GET data transfer.
- OLED display of selected readings and sensor status.
- DHT11 humidity and GPS UART parsing on the hub.
- Buzzer and LED indication for a recent ECG lead-off condition.
- Individual sensor and peripheral test sketches.

## Reported project progress

The project owner has reported completed hardware assembly, testing of all sensors, working belt-to-hub communication and availability of firmware. The source archive does not contain the associated serial logs or measured test records.

## Items to verify or improve

1. Confirm the exact ESP32 board variants and the GPS breakout model.
2. Review boot-strapping pin use on GPIO2, GPIO5 and GPIO15.
3. Check power, logic-level compatibility and ADC input limits on the assembled hardware.
4. Review Wi-Fi credentials and remove hard-coded secrets from public source.
5. If cloud upload is required, configure AP+STA networking and Firebase credentials securely; the current Firebase feature is disabled.
6. Add recorded sensor test outputs, calibration procedure and repeatable integration-test results.
7. Define and validate any signal-processing or event-detection logic before describing measurements as clinically meaningful.
8. Review electrical isolation and battery operation before any ECG electrode contact.

## Documentation policy

Keep source-code behaviour, owner-reported test status and future development ideas clearly separated. Do not describe a planned feature as implemented unless the firmware and test evidence support that claim.
