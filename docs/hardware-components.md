# Hardware Components

This list reflects the supplied firmware and its companion README. Some module identities are specified as assumptions in that README and should be checked against the physical hardware before final wiring.

## Belt module

| Component | Quantity | Firmware use |
|---|---:|---|
| ESP32 DevKit V1 / ESP32-WROOM-32 | 1 | Belt controller; board variant to verify |
| AD8232 ECG module | 1 | ECG analog output and lead-off signals |
| MAX30102 | 1 | Red/IR optical readings and basic beat-derived BPM estimate |
| DS18B20 | 1 | Contact-temperature reading |
| FSR402 | 4 | Four analog force readings |
| MPU6050 | 1 | Acceleration and gyroscope readings |
| 10 kΩ resistor | 4 | FSR voltage-divider circuits |
| 4.7 kΩ resistor | 1 | DS18B20 data-line pull-up |
| ECG electrodes | 3 | Electrode connection to AD8232 |
| 3.7 V rechargeable battery | 1 | Belt power source listed in the firmware pack |
| TP4056 charging module | 1 | Charging module listed in the firmware pack; protection variant should be verified |
| Power switch | 1 | Belt power control |

## Hub module

| Component | Quantity | Firmware use |
|---|---:|---|
| ESP32 DevKit V1 / ESP32-WROOM-32 | 1 | Hub controller; board variant to verify |
| SSD1306 0.96-inch OLED, 128×64 | 1 | Displays selected sensor values and status |
| NEO-6M GPS module | 1 | GPS UART input; model is an assumption to verify |
| DHT11 | 1 | Humidity reading; sensor type is specified in firmware |
| Active buzzer | 1 | Lead-off indication |
| LED | 1 | Lead-off indication |
| 220 Ω resistor | 1 | LED series resistor |
| USB power supply | 1 | Hub power source listed in the firmware pack |

## Common build items

Jumper wires, breadboard or custom PCB, headers/connectors, insulated wiring, belt fabric, sensor holders and a hub enclosure.

## Important interpretation

The firmware's MAX30102 path reads red and infrared values and derives a basic BPM estimate. It does not implement SpO₂ calculation. The FSR channels are raw ADC readings; the firmware does not classify them as fetal kicks or contractions. The DS18B20 reading is contact temperature, not core body temperature.
