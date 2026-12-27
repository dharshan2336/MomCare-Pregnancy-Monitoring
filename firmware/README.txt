MOMCARE ESP32 FIRMWARE PACK

Assumptions used (verify before wiring/uploading):
- Both boards: ESP32 DevKit V1 / ESP32-WROOM-32.
- Humidity sensor: DHT11 on Hub GPIO15.
- GPS: NEO-6M UART module on Hub (GPS TX -> GPIO16, GPS RX -> GPIO17).
- Belt sensors: AD8232, MAX30102, DS18B20, 4x FSR402, MPU6050.
- Belt sends HTTP GET data to Hub AP at 192.168.4.1:80/data.
- Hub AP SSID MomCareHub, password 12345678.

IMPORTANT NETWORK NOTE:
The Hub sketch starts its own AP. Firebase upload is intentionally disabled by default because the exact Realtime Database URL and valid Firebase credentials must be copied from your Firebase project. Fill in the placeholders and set FIREBASE_ENABLED to 1 only after verifying them. The Hub's AP+STA Wi-Fi behavior depends on the router/hotspot channel; test Belt-to-Hub first with Firebase disabled.

LIBRARIES (Arduino Library Manager):
- Adafruit SSD1306
- Adafruit GFX Library
- DHT sensor library (Adafruit)
- TinyGPSPlus
- OneWire
- DallasTemperature
- Adafruit MPU6050
- Adafruit Unified Sensor
- SparkFun MAX3010x Sensor Library
- Firebase ESP Client by Mobizt (only for optional Firebase upload)

PIN MAP — BELT:
FSR1 GPIO34, FSR2 GPIO35, FSR3 GPIO32, FSR4 GPIO33 (each divider: 3V3 -> FSR -> ADC node -> 10k resistor -> GND)
AD8232 OUTPUT GPIO36, LO+ GPIO25, LO- GPIO26, VCC 3V3, GND GND
DS18B20 DATA GPIO4 with 4.7k pull-up from DATA to 3V3
MAX30102 SDA GPIO21, SCL GPIO22
MPU6050 SDA GPIO21, SCL GPIO22 (shared I2C bus)

PIN MAP — HUB:
OLED SDA GPIO21, SCL GPIO22, VCC 3V3, GND GND
GPS TX -> ESP32 GPIO16 (RX2); GPS RX -> GPIO17 (TX2); power per breakout specification
DHT11 DATA GPIO15, VCC 3V3, GND GND
Buzzer GPIO5 (use transistor driver if buzzer current exceeds GPIO capability)
LED GPIO2 through 220 ohm resistor to LED anode; LED cathode to GND

FILES:
1. MomCare_Belt.ino — integrated Belt firmware
2. MomCare_Hub.ino — Hub receiver, OLED, alerts, GPS/DHT, optional Firebase
3. Test_FSR.ino
4. Test_AD8232.ino
5. Test_DS18B20.ino
6. Test_I2C_MAX30102_MPU6050.ino
7. Test_Hub_Peripherals.ino

UPLOAD ORDER:
1. Upload MomCare_Hub.ino to Hub and open Serial Monitor at 115200.
2. Confirm AP IP is 192.168.4.1.
3. Upload MomCare_Belt.ino to Belt. Connect Belt to MomCareHub using password 12345678.
4. Confirm Hub Serial Monitor receives values.
5. Test each sensor individually if any reading is invalid.

KNOWN LIMITATIONS:
- MAX30102 code reports raw red/IR and a basic beat-derived BPM estimate; it does NOT calculate medically validated SpO2.
- FSR values are raw ADC readings, not validated fetal movement/kick counts.
- DS18B20 measures local skin/contact temperature, not core body temperature.
- AD8232 ECG waveform is raw signal, not a diagnosis.
- GPS may not get a fix indoors.
- This is a prototype, not a medical diagnostic or monitoring device.

ELECTRICAL SAFETY:
Never connect a person wearing AD8232 electrodes to a non-isolated, mains-connected or USB-connected setup. Use a battery-powered, electrically isolated prototype while electrodes are attached. Do not use this prototype for clinical decisions.