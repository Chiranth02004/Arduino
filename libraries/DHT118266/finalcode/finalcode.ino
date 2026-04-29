// Define motor control pins
#define motor1Pin1 3  // L293D Motor 1 Input 1 (Pin 1)
#define motor1Pin2 4  // L293D Motor 1 Input 2 (Pin 2)
#define motorEnable 5 // L293D Motor 1 Enable Pin (Pin 1)

void setup() {
  // Initialize motor control pins as outputs
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motorEnable, OUTPUT);
  
  // Enable the motor
  digitalWrite(motorEnable, HIGH);
}

void loop() {
  // Motor runs forward
  digitalWrite(motor1Pin1, HIGH);  // Set motor1Pin1 HIGH
  digitalWrite(motor1Pin2, LOW);   // Set motor1Pin2 LOW
  delay(2000);                     // Run for 2 seconds

  // Motor stops
  digitalWrite(motor1Pin1, LOW);   // Set motor1Pin1 LOW
  digitalWrite(motor1Pin2, LOW);   // Set motor1Pin2 LOW
  delay(1000);                     // Stop for 1 second

  // Motor runs backward
  digitalWrite(motor1Pin1, LOW);   // Set motor1Pin1 LOW
  digitalWrite(motor1Pin2, HIGH);  // Set motor1Pin2 HIGH
  delay(2000);                     // Run for 2 seconds

  // Motor stops again
  digitalWrite(motor1Pin1, LOW);   // Set motor1Pin1 LOW
  digitalWrite(motor1Pin2, LOW);   // Set motor1Pin2 LOW
  delay(1000);                     // Stop for 1 second
}
