#include <Arduino.h>
#include "MotorControl.h"

// Motor pins for MX1508
const int MotorControl::IN1 = 12;
const int MotorControl::IN2 = 13;
const int MotorControl::IN3 = 15;
const int MotorControl::IN4 = 14;

#define PWM_FREQ 20000  // 20 kHz
#define PWM_RES 8       // 8-bit (0–255)

void MotorControl::begin() {
  // Attach PWM directly to pins (new API)
  ledcAttach(IN1, PWM_FREQ, PWM_RES);
  ledcAttach(IN2, PWM_FREQ, PWM_RES);
  ledcAttach(IN3, PWM_FREQ, PWM_RES);
  ledcAttach(IN4, PWM_FREQ, PWM_RES);

  stop();
}

void MotorControl::driveFromJoystick(int ch0, int ch1) {
  int speed = map(ch1, 0, 200, -255, 255);
  int turn  = map(ch0, 0, 200, -255, 255);

  int motorA = constrain(speed + turn, -255, 255);
  int motorB = constrain(speed - turn, -255, 255);

  if (abs(motorA) < 10) motorA = 0;
  if (abs(motorB) < 10) motorB = 0;

  // Motor A
  if (motorA > 0) {
    ledcWrite(IN1, motorA);
    ledcWrite(IN2, 0);
  } else if (motorA < 0) {
    ledcWrite(IN1, 0);
    ledcWrite(IN2, -motorA);
  } else {
    ledcWrite(IN1, 0);
    ledcWrite(IN2, 0);
  }

  // Motor B
  if (motorB > 0) {
    ledcWrite(IN3, motorB);
    ledcWrite(IN4, 0);
  } else if (motorB < 0) {
    ledcWrite(IN3, 0);
    ledcWrite(IN4, -motorB);
  } else {
    ledcWrite(IN3, 0);
    ledcWrite(IN4, 0);
  }

  // Serial.printf("Joystick ch0:%d, ch1:%d | A:%d, B:%d\n", ch0, ch1, motorA, motorB);
}

void MotorControl::forward() {
  ledcWrite(IN1, 200); ledcWrite(IN2, 0);
  ledcWrite(IN3, 200); ledcWrite(IN4, 0);
}

void MotorControl::backward() {
  ledcWrite(IN1, 0); ledcWrite(IN2, 200);
  ledcWrite(IN3, 0); ledcWrite(IN4, 200);
}

void MotorControl::spinLeft() {
  ledcWrite(IN1, 0); ledcWrite(IN2, 200);
  ledcWrite(IN3, 200); ledcWrite(IN4, 0);
}

void MotorControl::spinRight() {
  ledcWrite(IN1, 200); ledcWrite(IN2, 0);
  ledcWrite(IN3, 0); ledcWrite(IN4, 200);
}

void MotorControl::rotateClockwise() {
  ledcWrite(IN1, 200); ledcWrite(IN2, 0);
  ledcWrite(IN3, 0);  ledcWrite(IN4, 200);
}

void MotorControl::rotateCounterClockwise() {
  ledcWrite(IN1, 0);  ledcWrite(IN2, 200);
  ledcWrite(IN3, 200); ledcWrite(IN4, 0);
}

void MotorControl::stop() {
  ledcWrite(IN1, 0);
  ledcWrite(IN2, 0);
  ledcWrite(IN3, 0);
  ledcWrite(IN4, 0);
}
