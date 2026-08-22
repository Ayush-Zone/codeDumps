#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>

class MotorControl {
public:
  static void begin();

  static void driveFromJoystick(int ch0, int ch1);

  static void forward();
  static void backward();
  static void spinLeft();
  static void spinRight();
  static void rotateClockwise();
  static void rotateCounterClockwise();
  static void stop();

private:
  static const int IN1;
  static const int IN2;
  static const int IN3;
  static const int IN4;
};

#endif
