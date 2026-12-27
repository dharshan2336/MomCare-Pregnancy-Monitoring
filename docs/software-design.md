# Software Design

The firmware is written for the Arduino framework on ESP32. The supplied pack contains two integrated sketches and five individual test sketches.

## Integrated firmware

### Belt: `firmware/MomCare_Belt.ino`

Main responsibilities:
- Configure ADC, OneWire and I²C interfaces.
- Initialise the DS18B20, MPU6050 and MAX30102.
- Read four FSR channels and AD8232 ECG/lead-off signals.
- Acquire motion data and optical red/IR readings.
- Estimate BPM using the `checkForBeat` helper and a smoothed interval calculation.
- Join the hub access point and send readings through HTTP GET approximately once per second.
- Print readings and HTTP response codes to Serial Monitor at 115200 baud.

### Hub: `firmware/MomCare_Hub.ino`

Main responsibilities:
- Start a Wi-Fi access point and an HTTP server.
- Parse belt readings received at `/data`.
- Read DHT11 humidity and GPS UART data.
- Refresh the SSD1306 display.
- Activate the LED and buzzer for a recent ECG lead-off indication.
- Provide optional Firebase code behind `FIREBASE_ENABLED`, which is set to 0 by default.

## Communication format

The belt sends HTTP GET parameters for:
- Four FSR channels: `f1` to `f4`
- ECG and lead-off: `ecg`, `lo`
- Temperature and BPM estimate: `temp`, `bpm`
- MAX30102 readings: `ir`, `red`
- MPU6050 axes: `ax`, `ay`, `az`, `gx`, `gy`, `gz`

The hub stores the latest received values in RAM. The supplied code does not implement persistent local storage.

## Test sketches

- `Test_FSR.ino`: reads the four FSR ADC channels.
- `Test_AD8232.ino`: prints timestamp, ECG ADC value and lead-off status.
- `Test_DS18B20.ino`: reports device count and temperature or a disconnected-sensor message.
- `Test_I2C_MAX30102_MPU6050.ino`: checks both I²C devices and prints available sensor values.
- `Test_Hub_Peripherals.ino`: checks OLED initialisation, DHT humidity and GPS parsing; it also toggles the buzzer and LED.

## Libraries listed in the firmware README

Adafruit SSD1306, Adafruit GFX, Adafruit DHT sensor library, TinyGPSPlus, OneWire, DallasTemperature, Adafruit MPU6050, Adafruit Unified Sensor, SparkFun MAX3010x Sensor Library, and Firebase ESP Client (optional cloud path).

## Configuration and implementation caveats

The firmware uses hard-coded Wi-Fi credentials and a fixed hub address. Change credentials before deployment. The hub's active Wi-Fi mode is AP-only; the Firebase code comments explicitly call for station/AP+STA configuration before enabling cloud upload. Credentials should not be committed to a public repository in a production version.
