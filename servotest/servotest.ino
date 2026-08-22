#include <Servo.h>

Servo myServo;  // create servo object

void setup() {
  Serial.begin(9600);  // Start serial communication
  myServo.attach(2);   // Attach servo to pin 2
  Serial.println("Starting servo test...");
}

void loop() {
  myServo.writeMicroseconds(1000);  // move to minimum position
  Serial.println("Servo set to 1000 microseconds (full reverse)");
  delay(5000);  // wait 5 seconds

  myServo.writeMicroseconds(1490);  // move to center (stop)
  Serial.println("Servo set to 1490 microseconds (stop)");
  delay(5000);  // wait 5 seconds

  myServo.writeMicroseconds(2000);  // move to maximum position
  Serial.println("Servo set to 2000 microseconds (full forward)");
  delay(5000);  // wait 5 seconds

  myServo.writeMicroseconds(1490);  // move to center (stop)
  Serial.println("Servo set to 1490 microseconds (stop)");
  delay(5000);  // wait 5 seconds
}
