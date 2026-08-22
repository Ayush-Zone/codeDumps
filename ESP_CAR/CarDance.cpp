#include "CarDance.h"
#include "MotorControl.h"

bool CarDance::active = false;
unsigned long CarDance::lastActionTime = 0;
int CarDance::step = 0;
int CarDance::ledFront = 2;  // Default, override in begin()
int CarDance::ledBack = 0;

void CarDance::begin(int ledFrontPin, int ledBackPin) {
  ledFront = ledFrontPin;
  ledBack = ledBackPin;
  pinMode(ledFront, OUTPUT);
  pinMode(ledBack, OUTPUT);
}

void CarDance::start() {
  active = true;
  step = 0;
  lastActionTime = millis();
}

void CarDance::stop() {
  active = false;
  MotorControl::driveFromJoystick(100, 100);  // Or stop motors
  digitalWrite(ledFront, HIGH);
  digitalWrite(ledBack, HIGH);
}

bool CarDance::isActive() {
  return active;
}

void CarDance::update() {
  if (!active) return;

  unsigned long now = millis();
  if (now - lastActionTime < 300) return; // 300 ms per step

  lastActionTime = now;
  performStep();
}

void CarDance::performStep() {
  switch (step) {
    case 0:
      MotorControl::driveFromJoystick(0, 200);  // forward
      digitalWrite(ledFront, HIGH);
      digitalWrite(ledBack, LOW);
      break;
    case 1:
      MotorControl::driveFromJoystick(200, 0);  // spin right
      digitalWrite(ledFront, LOW);
      digitalWrite(ledBack, HIGH);
      break;
    case 2:
      MotorControl::driveFromJoystick(0, -200); // backward
      digitalWrite(ledFront, HIGH);
      digitalWrite(ledBack, HIGH);
      break;
    case 3:
      MotorControl::driveFromJoystick(-200, 0); // spin left
      digitalWrite(ledFront, LOW);
      digitalWrite(ledBack, LOW);
      break;
    default:
      step = -1;  // reset next cycle
      break;
  }

  step++;
}
