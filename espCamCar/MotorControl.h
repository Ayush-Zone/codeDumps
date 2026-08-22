#ifndef MOTORCONTROL_H
#define MOTORCONTROL_H

#include <Arduino.h>

class MotorControl {
public:
    static const int IN1;
    static const int IN2;
    static const int IN3;
    static const int IN4;

    void begin();
    void driveFromJoystick(int ch0, int ch1);
    void stop();
    void update();

private:
    int _motorA = 0;
    int _motorB = 0;
};

#endif
