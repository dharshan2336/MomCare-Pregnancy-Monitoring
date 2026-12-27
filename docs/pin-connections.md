# Pin Connections

The following GPIO assignments are taken from the supplied firmware and its README. Check the exact ESP32 board and breakout versions before building or powering the circuit.

## Belt module

| Component / signal | ESP32 pin | Notes |
|---|---:|---|
| FSR1 | GPIO34 | Analog input |
| FSR2 | GPIO35 | Analog input |
| FSR3 | GPIO32 | Analog input |
| FSR4 | GPIO33 | Analog input |
| AD8232 OUTPUT | GPIO36 | Analog ECG input |
| AD8232 LO+ | GPIO25 | Lead-off input |
| AD8232 LO− | GPIO26 | Lead-off input |
| DS18B20 DATA | GPIO4 | 4.7 kΩ pull-up to 3.3 V |
| MAX30102 SDA | GPIO21 | Shared I²C bus |
| MAX30102 SCL | GPIO22 | Shared I²C bus |
| MPU6050 SDA | GPIO21 | Shared I²C bus |
| MPU6050 SCL | GPIO22 | Shared I²C bus |

Each FSR uses a voltage divider: 3.3 V → FSR → ADC node → 10 kΩ resistor → GND. Confirm the ADC node cannot exceed the ESP32 input range.

AD8232 power is specified as 3.3 V with common ground in the firmware README. Follow the exact breakout documentation.

## Hub module

| Component / signal | ESP32 pin | Notes |
|---|---:|---|
| OLED SDA | GPIO21 | I²C |
| OLED SCL | GPIO22 | I²C |
| GPS TX | GPIO16 | ESP32 UART2 RX |
| GPS RX | GPIO17 | ESP32 UART2 TX |
| DHT11 DATA | GPIO15 | DHT11 data |
| Buzzer signal | GPIO5 | Use a transistor driver if required by buzzer current |
| LED anode | GPIO2 through 220 Ω | LED cathode to GND |

The OLED is configured at I²C address 0x3C in the sketch. GPS power must follow the specific breakout's voltage requirements.

## Wiring checks before use

- GPIO2, GPIO5 and GPIO15 are ESP32 strapping pins. Confirm attached circuits do not interfere with boot.
- Verify the GPS breakout's supply and logic-level requirements.
- Verify the OLED module's voltage compatibility.
- Keep all FSR divider outputs within the ESP32 ADC input range.
- Use a battery-powered, electrically isolated prototype while ECG electrodes are attached. Do not connect a person wearing electrodes to a non-isolated USB/mains-connected circuit.

This pin map documents the supplied code; it is not a substitute for checking the assembled circuit.
