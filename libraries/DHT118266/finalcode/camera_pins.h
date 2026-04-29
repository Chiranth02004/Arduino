#include <SPIFFS.h>
#include <FS.h>

const int analogPin = 34;
const char* logFileName = "/sensor_log.txt";

void setup() {
  Serial.begin(115200);
 
  if (SPIFFS.begin(true)) {
    Serial.println("SPIFFS mounted successfully.");
  } else {
    Serial.println("SPIFFS mount failed. Check your filesystem.");
  }
}

void loop() {
  // Read sensor data from analog pin 34
  int sensorData = analogRead(analogPin);

  // Open the log file in append mode
  File logFile = SPIFFS.open(logFileName, "a");

  if (logFile) {
    // Append the sensor data and a timestamp to the log file
    logFile.print(millis());
    logFile.print(": ");
    logFile.print(sensorData);
    logFile.println(); // Start a new line
    logFile.close();
  } else {
    Serial.println("Failed to open log file for writing.");
  }

  delay(1000); // Log data every 1 second

  if (Serial.available() > 0) {
    char command = Serial.read();
    if (command == 'S') {
      // If 'S' is received via serial, output the entire log file
      readLogFile();
    }
  }
}

void readLogFile() {
  File logFile = SPIFFS.open(logFileName, "r");
  if (logFile) {
    Serial.println("Log file contents:");
    while (logFile.available()) {
      Serial.write(logFile.read());
    }
    logFile.close();
  } else {
    Serial.println("Failed to open log file for reading.");
  }
}