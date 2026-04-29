#include <Arduino.h>

#include <Servo.h>   // Include the Servo library


Servo myServo;       // Create a servo object

void setup() {
  myServo.attach(9);   // Servo signal connected to pin 9
}

void loop() {
  myServo.write(0);    // Move to 0 degrees
  delay(5000);         // Wait 5 seconds

  myServo.write(90);   // Move to 90 degrees
  delay(5000);         // Wait 5 seconds

  myServo.write(180);  // Move to 180 degrees
  delay(5000);         // Wait 5 seconds

  myServo.write(0);    // Return to 0 degrees
  delay(5000);         // Wait 5 seconds
}
