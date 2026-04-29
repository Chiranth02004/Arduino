#include <ESP8266WiFi.h>
#include "ThingSpeak.h"
#include <dht11.h>
#define DHT11PIN 0
dht11 DHT11;
const char* ssid = "POCO X3"; // your network SSID (name)
const char* password = "12345467890"; // your network password
WiFiClient client;
unsigned long myChannelNumber = 2618058;
const char * myWriteAPIKey = "5NGCXP1NNPLRBP9K";
// Timer variables
unsigned long lastTime = 0;
unsigned long timerDelay = 30000;
void setup()
{

 Serial.begin(115200); //Initialize serial
 WiFi.mode(WIFI_STA);
 ThingSpeak.begin(client); // Initialize ThingSpeak
}
void loop()
{
 int chk = DHT11.read(DHT11PIN);
 if ((millis() - lastTime) > timerDelay)
 {
 // Connect or reconnect to WiFi
 if (WiFi.status() != WL_CONNECTED)
 {
 Serial.print("Attempting to connect");
 while (WiFi.status() != WL_CONNECTED)
 {
 WiFi.begin(ssid, password);
 delay(5000);
 }
 Serial.println("\nConnected.");
 }
 float h = DHT11.humidity;
 float t = DHT11.temperature;

 ThingSpeak.setField(1, t);
 ThingSpeak.setField(2, h);
 int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
 if (x == 200) {
 Serial.println("Channel update successful.");
 }
 else {
 Serial.println("Problem updating channel. HTTP error code " + String(x));
 }
 lastTime = millis();
 }}
