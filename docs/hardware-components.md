# Hardware Components

This document lists the hardware components in the current MomCare design.

## Belt module

| Component | Quantity | Description |
|---|---:|---|
| AD8232 ECG sensor module | 1 | Used for ECG signal sensing. |
| MAX30102 sensor module | 1 | Used for pulse oximetry and heart-rate sensing. |
| DS18B20 temperature sensor | 1 | Used for temperature measurement. |
| FSR402 force-sensitive resistor | 4 | Four force-sensitive sensors are included in the belt design. |
| MPU6050 module | 1 | Provides accelerometer and gyroscope measurements for motion sensing. |

## Hub module

| Component | Quantity | Description |
|---|---:|---|
| ESP32 | 1 | Main controller in the hub. |
| OLED display | 1 | Local display. |
| Buzzer | 1 | Audible indication. |
| LED | 1 | Visual indication. |
| Humidity sensor | 1 | Environmental humidity sensing. |

## Notes

- GPS was removed from the current design.
- Exact module variants, operating voltages, power requirements and interface details should be added after the selected hardware is confirmed.
