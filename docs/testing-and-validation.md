# Testing and Validation

The firmware pack includes separate sketches for individual sensor and hub-peripheral checks. The project owner has reported that the sensors were tested and the belt-to-hub communication is working. The source archive itself contains test programs, but it does not include serial logs, measurement records, photographs or calibration evidence. The reported status is therefore recorded separately from independently inspectable test evidence.

## Test sketches included

| Test sketch | Test scope | What the sketch outputs |
|---|---|---|
| `Test_FSR.ino` | Four FSR channels | Raw ADC values for FSR1–FSR4 |
| `Test_AD8232.ino` | AD8232 | Timestamp, raw ECG ADC value and lead-off flag |
| `Test_DS18B20.ino` | DS18B20 | Detected device count and temperature or disconnected-sensor message |
| `Test_I2C_MAX30102_MPU6050.ino` | MAX30102 and MPU6050 | Device initialisation status, acceleration and raw IR/red readings |
| `Test_Hub_Peripherals.ino` | Hub peripherals | OLED initialisation status, humidity, GPS status and buzzer/LED toggle |

## Integrated firmware checks

The integrated sketches provide serial output and status handling for:
- Belt Wi-Fi connection and reconnection attempts
- HTTP response from the hub
- Hub receipt of belt data
- OLED display refresh
- Stale-data detection after five seconds
- Lead-off-based buzzer and LED indication

## Reported project status

| Area | Reported status |
|---|---|
| Hardware assembly | Complete |
| Sensor testing | All sensors tested |
| Belt-to-hub communication | Working |
| Firmware | Available |

These are project-owner-reported statuses. Test logs and measured values have not been included in the repository yet.

## Validation limitations

The supplied code does not calculate SpO₂, convert FSR readings into validated fetal movement events, or establish clinical accuracy. The DS18B20 measures contact temperature, and the AD8232 stream is raw ECG signal data. No clinical validation or medical-device certification is demonstrated by these tests.
