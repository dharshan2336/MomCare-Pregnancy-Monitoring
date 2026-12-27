# Working Principle

The supplied MomCare firmware runs across two ESP32 modules: a belt-side sensor unit and a hub-side receiver.

## 1. Belt-side acquisition

At startup, the belt ESP32 configures its ADC inputs, starts the OneWire temperature sensor, initialises the shared I²C bus, and attempts to initialise the MPU6050 and MAX30102. It then connects to the hub's Wi-Fi access point.

During the main loop it:
- Reads all four FSR analog channels.
- Reads the AD8232 ECG analog output and checks the two lead-off pins.
- Requests a DS18B20 temperature conversion.
- Reads acceleration and gyroscope values when the MPU6050 is detected.
- Reads MAX30102 red and infrared values when the sensor is detected.
- Uses the SparkFun beat-detection helper to produce a smoothed BPM estimate when a beat is detected.

Approximately every second, the belt prints a serial summary and, when connected, sends the values to the hub using an HTTP GET request. The loop includes a short delay and retries the Wi-Fi connection periodically if disconnected.

## 2. Hub reception

The hub starts a Wi-Fi access point named `MomCareHub` and runs an HTTP server on port 80. The belt sends readings to the `/data` endpoint. The handler parses the query parameters and updates the hub's in-memory data structure.

## 3. Display and local indication

The hub refreshes the OLED approximately once per second. It shows belt status, BPM estimate, temperature, four FSR values, ECG/lead-off values, humidity and GPS status.

The hub reads humidity from the DHT11 approximately every three seconds and continuously feeds available GPS UART data to TinyGPSPlus.

The buzzer and LED turn on when the hub has received recent belt data and the lead-off value is 1. If no data has arrived or the latest data is more than five seconds old, that alert condition is suppressed.

## 4. Optional cloud path

The hub sketch contains optional Firebase Realtime Database upload functions, but the compile-time setting is disabled by default. The default setup starts AP-only Wi-Fi, so the cloud path requires additional network configuration and credentials before it can operate.

## Interpretation limits

The firmware does not classify FSR readings as fetal kicks or contractions. It does not calculate SpO₂. Its BPM value is a basic beat-derived estimate; ECG is raw signal data. The system should not be used for clinical decisions.
