#include <OneWire.h>
#include <DallasTemperature.h>
#define ONE_WIRE_PIN 4
OneWire oneWire(ONE_WIRE_PIN);DallasTemperature ds(&oneWire);
void setup(){Serial.begin(115200);ds.begin();Serial.print("Devices found: ");Serial.println(ds.getDeviceCount());}
void loop(){ds.requestTemperatures();float t=ds.getTempCByIndex(0);if(t==DEVICE_DISCONNECTED_C)Serial.println("DS18B20 NOT DETECTED: check DATA and 4.7k pull-up");else{Serial.print("Temperature C: ");Serial.println(t,2);}delay(1000);}