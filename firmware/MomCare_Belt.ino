#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "MAX30105.h"
#include "heartRate.h"

const char* WIFI_SSID = "MomCareHub";
const char* WIFI_PASS = "12345678";
const char* HUB_URL = "http://192.168.4.1/data";

const int FSR_PINS[4] = {34, 35, 32, 33};
const int ECG_PIN = 36;
const int LO_PLUS_PIN = 25;
const int LO_MINUS_PIN = 26;
const int ONE_WIRE_PIN = 4;

OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature tempSensor(&oneWire);
Adafruit_MPU6050 mpu;
MAX30105 particleSensor;
bool mpuOK = false, maxOK = false;
float bpm = 0;
long lastBeat = 0;
unsigned long lastSend = 0;

void connectHub() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to MomCareHub");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(300); Serial.print('.');
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Belt IP: "); Serial.println(WiFi.localIP());
  } else Serial.println("Hub Wi-Fi not connected; will retry in loop.");
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(ECG_PIN, ADC_11db);
  for (int i = 0; i < 4; i++) analogSetPinAttenuation(FSR_PINS[i], ADC_11db);
  pinMode(LO_PLUS_PIN, INPUT);
  pinMode(LO_MINUS_PIN, INPUT);
  Wire.begin(21, 22);
  tempSensor.begin();

  mpuOK = mpu.begin();
  if (mpuOK) {
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  }
  maxOK = particleSensor.begin(Wire, I2C_SPEED_FAST);
  if (maxOK) {
    particleSensor.setup();
    particleSensor.setPulseAmplitudeRed(0x1F);
    particleSensor.setPulseAmplitudeIR(0x1F);
    particleSensor.setPulseAmplitudeGreen(0);
  }
  Serial.printf("MPU6050: %s | MAX30102: %s\n", mpuOK ? "OK" : "NOT FOUND", maxOK ? "OK" : "NOT FOUND");
  connectHub();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    static unsigned long retryAt = 0;
    if (millis() - retryAt > 8000) { retryAt = millis(); WiFi.disconnect(); WiFi.begin(WIFI_SSID, WIFI_PASS); }
  }

  int fsr[4];
  for (int i = 0; i < 4; i++) fsr[i] = analogRead(FSR_PINS[i]);
  int ecg = analogRead(ECG_PIN);
  int leadOff = (digitalRead(LO_PLUS_PIN) || digitalRead(LO_MINUS_PIN)) ? 1 : 0;

  tempSensor.requestTemperatures();
  float tempC = tempSensor.getTempCByIndex(0);

  float ax = 0, ay = 0, az = 0, gx = 0, gy = 0, gz = 0;
  if (mpuOK) {
    sensors_event_t a, g, t;
    mpu.getEvent(&a, &g, &t);
    ax = a.acceleration.x; ay = a.acceleration.y; az = a.acceleration.z;
    gx = g.gyro.x; gy = g.gyro.y; gz = g.gyro.z;
  }

  long ir = 0, red = 0;
  if (maxOK) {
    ir = particleSensor.getIR();
    red = particleSensor.getRed();
    if (checkForBeat(ir)) {
      long now = millis();
      long delta = now - lastBeat;
      lastBeat = now;
      if (delta > 0) {
        float candidate = 60000.0 / delta;
        if (candidate >= 40 && candidate <= 200) bpm = 0.8 * bpm + 0.2 * candidate;
      }
    }
  }

  if (millis() - lastSend >= 1000) {
    lastSend = millis();
    Serial.printf("FSR:%d,%d,%d,%d ECG:%d LO:%d Temp:%.2f BPM:%.1f IR:%ld RED:%ld MPU:%.2f,%.2f,%.2f\n",
      fsr[0], fsr[1], fsr[2], fsr[3], ecg, leadOff, tempC, bpm, ir, red, ax, ay, az);

    if (WiFi.status() == WL_CONNECTED) {
      String url = String(HUB_URL) + "?f1=" + fsr[0] + "&f2=" + fsr[1] + "&f3=" + fsr[2] + "&f4=" + fsr[3] +
        "&ecg=" + ecg + "&lo=" + leadOff + "&temp=" + String(tempC, 2) + "&bpm=" + String(bpm, 1) +
        "&ir=" + String(ir) + "&red=" + String(red) + "&ax=" + String(ax, 2) + "&ay=" + String(ay, 2) + "&az=" + String(az, 2) +
        "&gx=" + String(gx, 2) + "&gy=" + String(gy, 2) + "&gz=" + String(gz, 2);
      HTTPClient http;
      http.setTimeout(1500);
      if (http.begin(url)) {
        int code = http.GET();
        Serial.printf("Hub HTTP response: %d\n", code);
        http.end();
      } else Serial.println("HTTP begin failed");
    }
  }
  delay(20);
}