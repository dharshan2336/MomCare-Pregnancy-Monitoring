#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "MAX30105.h"
Adafruit_MPU6050 mpu;MAX30105 maxSensor;bool mpuOK=false,maxOK=false;
void setup(){Serial.begin(115200);Wire.begin(21,22);mpuOK=mpu.begin();maxOK=maxSensor.begin(Wire,I2C_SPEED_FAST);Serial.printf("MPU6050 %s | MAX30102 %s\n",mpuOK?"OK":"FAIL",maxOK?"OK":"FAIL");if(maxOK)maxSensor.setup();}
void loop(){if(mpuOK){sensors_event_t a,g,t;mpu.getEvent(&a,&g,&t);Serial.printf("MPU ax=%.2f ay=%.2f az=%.2f m/s2 | ",a.acceleration.x,a.acceleration.y,a.acceleration.z);}if(maxOK)Serial.printf("MAX IR=%ld RED=%ld",maxSensor.getIR(),maxSensor.getRed());Serial.println();delay(500);}