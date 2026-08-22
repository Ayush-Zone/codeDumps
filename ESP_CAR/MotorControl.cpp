#include "MotorControl.h"

const int MotorControl::IN1 = 13; //  Motor A
const int MotorControl::IN2 = 15; // 
const int MotorControl::IN3 = 14; //  Motor B
const int MotorControl::IN4 = 12; //

void MotorControl::begin() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  analogWriteRange(255);
}

void MotorControl::driveFromJoystick(int ch0, int ch1) {
  int speed = map(ch1, 0, 200, -255, 255);  // Forward/Backward
  int turn  = map(ch0, 0, 200, -255, 255);  // Left/Right

  int motorA = constrain(speed + turn, -255, 255);
  int motorB = constrain(speed - turn, -255, 255);

  if (abs(motorA) < 10) motorA = 0;
  if (abs(motorB) < 10) motorB = 0;

  // Motor A control
  if (motorA > 0) {
    analogWrite(IN1, motorA);
    digitalWrite(IN2, LOW);
  } else if (motorA < 0) {
    analogWrite(IN2, -motorA);
    digitalWrite(IN1, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  // Motor B control
  if (motorB > 0) {
    analogWrite(IN3, motorB);
    digitalWrite(IN4, LOW);
  } else if (motorB < 0) {
    analogWrite(IN4, -motorB);
    digitalWrite(IN3, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }

  Serial.printf("Joystick ch0: %d, ch1: %d | A: %d, B: %d\n", ch0, ch1, motorA, motorB);
}

void MotorControl::forward() {
  analogWrite(IN1, 200);
  digitalWrite(IN2, LOW);
  analogWrite(IN3, 200);
  digitalWrite(IN4, LOW);
}

void MotorControl::backward() {
  analogWrite(IN2, 200);
  digitalWrite(IN1, LOW);
  analogWrite(IN4, 200);
  digitalWrite(IN3, LOW);
}

void MotorControl::spinLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(IN3, 200);
  digitalWrite(IN4, LOW);
}

void MotorControl::spinRight() {
  analogWrite(IN1, 200);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void MotorControl::rotateClockwise() {
  analogWrite(IN1, 200);
  digitalWrite(IN2, LOW);
  analogWrite(IN4, 200);
  digitalWrite(IN3, LOW);
}

void MotorControl::rotateCounterClockwise() {
  analogWrite(IN2, 200);
  digitalWrite(IN1, LOW);
  analogWrite(IN3, 200);
  digitalWrite(IN4, LOW);
}

void MotorControl::stop() {
  analogWrite(IN1, 0);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, 0);
}
