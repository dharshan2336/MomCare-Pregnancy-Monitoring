# System Architecture

MomCare uses two independent ESP32 modules: a wearable belt transmitter and a monitoring hub receiver. The supplied sketches implement the data path between them over Wi-Fi and HTTP.

## Belt module

The belt firmware acquires readings from the following components:

| Component | Firmware role |
|---|---|
| AD8232 | Reads ECG analog output and lead-off pins |
| MAX30102 | Reads red/IR values and estimates BPM using beat detection |
| DS18B20 | Reads contact temperature over OneWire |
| 4 × FSR402 | Reads four analog force-sensor channels |
| MPU6050 | Reads three-axis acceleration and gyroscope values |

The belt uses GPIO21 and GPIO22 for the shared I²C bus. It joins the hub access point as a Wi-Fi station and sends a set of readings approximately once per second.

## Hub module

The hub firmware includes:

| Component | Firmware role |
|---|---|
| ESP32 | Creates the Wi-Fi access point and runs the HTTP server |
| SSD1306 OLED | Displays selected belt readings, humidity and GPS status |
| DHT11 | Reads ambient humidity |
| NEO-6M-compatible GPS UART input | Parses GPS data through TinyGPSPlus |
| Buzzer and LED | Indicate an ECG lead-off condition when recent belt data is available |

The GPS model is identified as NEO-6M in the firmware README; verify the physical breakout before wiring.

## Communication path

1. The hub starts an access point named `MomCareHub`.
2. The belt connects to that access point.
3. The belt sends HTTP GET requests to `http://192.168.4.1/data`.
4. The hub HTTP handler stores the received values in its in-memory data structure.
5. The OLED refreshes approximately once per second.
6. The buzzer and LED are activated if lead-off is reported and the last belt update is no more than five seconds old.

## Cloud connection status

Optional Firebase Realtime Database upload code is present in the hub sketch, but it is disabled by default. The active setup configures Wi-Fi AP mode only. Cloud upload is therefore not part of the default running path and needs AP+STA/network configuration plus valid Firebase credentials before it can be used.
