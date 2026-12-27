#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <TinyGPSPlus.h>

#define FIREBASE_ENABLED 0
#if FIREBASE_ENABLED
#include <Firebase_ESP_Client.h>
#define API_KEY "PASTE_FIREBASE_WEB_API_KEY"
#define DATABASE_URL "https://YOUR-PROJECT-default-rtdb.REGION.firebasedatabase.app/"
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;
bool firebaseReady = false;
#endif

const char* AP_SSID = "MomCareHub";
const char* AP_PASS = "12345678";
#define DHTPIN 15
#define DHTTYPE DHT11
#define BUZZER_PIN 5
#define LED_PIN 2
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

WebServer server(80);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DHT dht(DHTPIN, DHTTYPE);
TinyGPSPlus gps;
HardwareSerial GPSSerial(2);

struct BeltData {
  int f1=0,f2=0,f3=0,f4=0,ecg=0,lo=0;
  float temp=0,bpm=0,ax=0,ay=0,az=0,gx=0,gy=0,gz=0;
  long ir=0,red=0;
  bool received=false;
  unsigned long updated=0;
} data;
float humidity=0;
unsigned long lastDht=0,lastDisplay=0,lastFirebase=0;

void handleData() {
  data.f1=server.arg("f1").toInt(); data.f2=server.arg("f2").toInt();
  data.f3=server.arg("f3").toInt(); data.f4=server.arg("f4").toInt();
  data.ecg=server.arg("ecg").toInt(); data.lo=server.arg("lo").toInt();
  data.temp=server.arg("temp").toFloat(); data.bpm=server.arg("bpm").toFloat();
  data.ir=server.arg("ir").toInt(); data.red=server.arg("red").toInt();
  data.ax=server.arg("ax").toFloat(); data.ay=server.arg("ay").toFloat(); data.az=server.arg("az").toFloat();
  data.gx=server.arg("gx").toFloat(); data.gy=server.arg("gy").toFloat(); data.gz=server.arg("gz").toFloat();
  data.received=true; data.updated=millis();
  server.send(200,"text/plain","MomCare data received");
}

void updateGPS() { while (GPSSerial.available()) gps.encode(GPSSerial.read()); }

void updateDHT() {
  if (millis()-lastDht >= 3000) {
    lastDht=millis();
    float h=dht.readHumidity();
    if (!isnan(h)) humidity=h;
  }
}

void updateAlerts() {
  bool stale = !data.received || millis()-data.updated > 5000;
  bool alert = (!stale && (data.lo == 1));
  digitalWrite(LED_PIN, alert ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, alert ? HIGH : LOW);
}

void drawDisplay() {
  if (millis()-lastDisplay < 1000) return;
  lastDisplay=millis();
  display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0);
  display.println("MOMCARE HUB");
  if (!data.received || millis()-data.updated > 5000) display.println("Belt: Waiting / stale");
  else {
    display.printf("BPM: %.0f  Temp: %.1fC\n",data.bpm,data.temp);
    display.printf("FSR: %d %d\n",data.f1,data.f2);
    display.printf("     %d %d\n",data.f3,data.f4);
    display.printf("ECG:%d LO:%d\n",data.ecg,data.lo);
  }
  display.printf("Humidity: %.0f%%\n",humidity);
  if (gps.location.isValid()) display.printf("GPS: %.4f,%.4f\n",gps.location.lat(),gps.location.lng());
  else display.println("GPS: No fix");
  display.display();
}

#if FIREBASE_ENABLED
void setupFirebase() {
  config.api_key=API_KEY;
  config.database_url=DATABASE_URL;
  if (Firebase.signUp(&config,&auth,"","")) {
    Firebase.begin(&config,&auth); Firebase.reconnectWiFi(true); firebaseReady=true;
    Serial.println("Firebase anonymous sign-in started");
  } else Serial.printf("Firebase sign-up failed: %s\n",config.signer.signupError.message.c_str());
}
void uploadFirebase() {
  if (!firebaseReady || !Firebase.ready() || millis()-lastFirebase<5000 || !data.received) return;
  lastFirebase=millis();
  FirebaseJson json;
  json.set("f1",data.f1); json.set("f2",data.f2); json.set("f3",data.f3); json.set("f4",data.f4);
  json.set("ecg",data.ecg); json.set("lead_off",data.lo); json.set("skin_temperature_c",data.temp);
  json.set("bpm_estimate",data.bpm); json.set("max30102_ir",data.ir); json.set("max30102_red",data.red);
  json.set("ax",data.ax); json.set("ay",data.ay); json.set("az",data.az);
  json.set("gx",data.gx); json.set("gy",data.gy); json.set("gz",data.gz);
  json.set("humidity_percent",humidity);
  if (gps.location.isValid()) { json.set("latitude",gps.location.lat()); json.set("longitude",gps.location.lng()); }
  if (!Firebase.RTDB.setJSON(&fbdo,"/MomCare/latest",&json)) Serial.printf("Firebase error: %s\n",fbdo.errorReason().c_str());
  else Serial.println("Firebase upload OK");
}
#endif

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN,OUTPUT); pinMode(LED_PIN,OUTPUT);
  digitalWrite(BUZZER_PIN,LOW); digitalWrite(LED_PIN,LOW);
  Wire.begin(21,22);
  if (!display.begin(SSD1306_SWITCHCAPVCC,0x3C)) Serial.println("OLED not found at 0x3C");
  dht.begin(); GPSSerial.begin(9600,SERIAL_8N1,16,17);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID,AP_PASS);
  Serial.print("Hub AP IP: "); Serial.println(WiFi.softAPIP());
  server.on("/data",HTTP_GET,handleData);
  server.on("/",HTTP_GET,[](){server.send(200,"text/plain","MomCare Hub is running. Send Belt data to /data");});
  server.begin();
#if FIREBASE_ENABLED
  setupFirebase();
#endif
}

void loop() {
  server.handleClient(); updateGPS(); updateDHT(); updateAlerts(); drawDisplay();
#if FIREBASE_ENABLED
  uploadFirebase();
#endif
}