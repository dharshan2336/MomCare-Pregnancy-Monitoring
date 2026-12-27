#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <TinyGPSPlus.h>
#define DHTPIN 15
#define DHTTYPE DHT11
#define BUZZER_PIN 5
#define LED_PIN 2
Adafruit_SSD1306 oled(128,64,&Wire,-1);DHT dht(DHTPIN,DHTTYPE);TinyGPSPlus gps;HardwareSerial GPSSerial(2);
void setup(){Serial.begin(115200);pinMode(BUZZER_PIN,OUTPUT);pinMode(LED_PIN,OUTPUT);Wire.begin(21,22);Serial.println(oled.begin(SSD1306_SWITCHCAPVCC,0x3C)?"OLED OK":"OLED FAIL");dht.begin();GPSSerial.begin(9600,SERIAL_8N1,16,17);}
void loop(){while(GPSSerial.available())gps.encode(GPSSerial.read());float h=dht.readHumidity();Serial.print("Humidity: ");if(isnan(h))Serial.println("DHT read failed");else Serial.println(h);if(gps.location.isValid()){Serial.print("GPS ");Serial.print(gps.location.lat(),6);Serial.print(',');Serial.println(gps.location.lng(),6);}else Serial.println("GPS waiting for fix");digitalWrite(LED_PIN,HIGH);digitalWrite(BUZZER_PIN,HIGH);delay(150);digitalWrite(LED_PIN,LOW);digitalWrite(BUZZER_PIN,LOW);delay(1850);}