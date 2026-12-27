#define ECG_PIN 36
#define LO_PLUS 25
#define LO_MINUS 26
void setup(){Serial.begin(115200);pinMode(LO_PLUS,INPUT);pinMode(LO_MINUS,INPUT);analogReadResolution(12);analogSetPinAttenuation(ECG_PIN,ADC_11db);}
void loop(){int lo=digitalRead(LO_PLUS)||digitalRead(LO_MINUS);int v=analogRead(ECG_PIN);Serial.print(millis());Serial.print(',');Serial.print(v);Serial.print(',');Serial.println(lo);delay(5);}