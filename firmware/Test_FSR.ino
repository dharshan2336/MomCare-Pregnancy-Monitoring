const int fsrPins[4]={34,35,32,33};
void setup(){Serial.begin(115200);analogReadResolution(12);for(int i=0;i<4;i++)analogSetPinAttenuation(fsrPins[i],ADC_11db);}
void loop(){for(int i=0;i<4;i++){Serial.print("FSR");Serial.print(i+1);Serial.print('=');Serial.print(analogRead(fsrPins[i]));Serial.print(i==3?'\n':'\t');}delay(500);}