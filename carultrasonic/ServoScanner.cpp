#include "ServoScanner.h"
#include <Arduino.h>

ServoScanner::ServoScanner(int servoPin) {
  pin = servoPin;
  currentAngle = 90;  // Default center
}

void ServoScanner::begin() {
  servo.attach(pin);
  rotateTo(currentAngle);
}

void ServoScanner::rotateTo(int angle) {
  angle = constrain(angle, 0, 180);
  servo.write(angle);
  delay(300);  // Wait for servo to reach
  currentAngle = angle;
}

int ServoScanner::scanAt(int angle, long dis) {
  rotateTo(angle);
  delay(100);  // Let sensor stabilize
  return dis;  // Call injected distance function
}

int ServoScanner::getCurrentAngle() {
  return currentAngle;
}
