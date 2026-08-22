#include <Servo.h>

Servo myServo;

void setup() {
  Serial.begin(9600);       // Start serial communication
  myServo.attach(9);        // Attach servo to pin 9
  Serial.println("Enter pulse width (1000 to 2000):");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');  // Read input until newline
    int pulseWidth = input.toInt();               // Convert input to integer

    if (pulseWidth >= 1000 && pulseWidth <= 2000) {
      myServo.writeMicroseconds(pulseWidth);      // Set servo pulse width
      Serial.print("Pulse set to: ");
      Serial.println(pulseWidth);
    } else {
      Serial.println("Invalid value. Enter 1000 to 2000.");
    }
  }
}
