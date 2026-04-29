
#define BLYNK_TEMPLATE_ID "TMPL3mkX0gn4V"
#define BLYNK_TEMPLATE_NAME "iot"
#define BLYNK_AUTH_TOKEN "RcaT5OOPbI4DlVnqNOWWCpPorpMz8ezU"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Your WiFi credentials
char ssid[] = "Workspace";
char pass[] = "passcode";

// LED pins
const int led1 = 5;   // GPIO 5
const int led2 = 18;  // GPIO 18

void setup()
{
  Serial.begin(115200);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// Control LED1 with virtual pin V1
BLYNK_WRITE(V1)
{
  int value = param.asInt();
  digitalWrite(led1, value);
}

// Control LED2 with virtual pin V2
BLYNK_WRITE(V2)
{
  int value = param.asInt();
  digitalWrite(led2, value);
}

void loop()
{
  Blynk.run();
}
