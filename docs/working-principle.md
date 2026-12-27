# Working Principle

MomCare is designed around a wearable belt module and a separate hub module.

## Proposed system arrangement

1. The belt module carries the AD8232, MAX30102, DS18B20, four FSR402 sensors and MPU6050.
2. These components are intended to collect the measurements associated with their respective sensing functions.
3. The hub contains an ESP32, OLED display, buzzer, LED and humidity sensor.
4. The hub is intended to provide the controller and local display and indication functions.

## Details still to be confirmed

The available project information does not yet specify:
- How readings are transferred from the belt to the hub
- How sensor signals are processed or combined
- What conditions trigger the buzzer or LED
- Which values are shown on the OLED
- Whether readings are stored or transmitted elsewhere

These details should be added only after the design and firmware behaviour are confirmed.
