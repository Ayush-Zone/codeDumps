#include "MotorControl.h"
#include <Arduino.h>

MotorControl::MotorControl(int IN1, int IN2, int IN3, int IN4) {
  in1 = IN1;
  in2 = IN2;
  in3 = IN3;
  in4 = IN4;
}

void MotorControl::begin() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
}

void MotorControl::forward(int duration) {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  delay(duration);
}

void MotorControl::backward(int duration) {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  delay(duration);
}

void MotorControl::turnLeft(int duration) {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  delay(duration);
}

void MotorControl::turnRight(int duration) {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  delay(duration);
}

void MotorControl::stop(int duration) {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  delay(duration);
}

void MotorControl::moveRaw(bool m1a, bool m1b, bool m2a, bool m2b) {
  digitalWrite(in1, m1a);
  digitalWrite(in2, m1b);
  digitalWrite(in3, m2a);
  digitalWrite(in4, m2b);
}
