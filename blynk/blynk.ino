#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3KkJJ8wYh"
#define BLYNK_TEMPLATE_NAME "ENERGY METER"
#define BLYNK_AUTH_TOKEN "-2dc0z4BFqptZG0smAswPWGxAxlvb_MO"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>  

char auth[] = "BLYNK_AUTH_TOKEN";  
char ssid[] = "OPPO";  
char pass[] = "password23"; 
const int currentSensorPin = A0;  
const float calibration = 30.0;  
void setup() {
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();
  readCurrentSensor();
}

void readCurrentSensor() {
  
  int sensorValue = analogRead(currentSensorPin);
  
 
  float voltage = sensorValue * (3.3 / 1023.0);
  
  
  float current = voltage * calibration;

  
  Blynk.virtualWrite(V1, current);

 
  Serial.print("Current: ");
  Serial.print(current);
  Serial.println(" A");
}