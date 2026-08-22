#include "MotorControl.h"

const int MotorControl::IN1 = 13;
const int MotorControl::IN2 = 12;
const int MotorControl::IN3 = 14;
const int MotorControl::IN4 = 15;

#define PWM_FREQ 20000
#define PWM_RES 8

void MotorControl::begin() {
    ledcAttach(IN1, 0, PWM_RES);
    ledcAttach(IN2, 1, PWM_RES);
    ledcAttach(IN3, 2, PWM_RES);
    ledcAttach(IN4, 3, PWM_RES);

    stop();
}

void MotorControl::stop() {
    _motorA = 0;
    _motorB = 0;
    ledcWrite(IN1, 0); ledcWrite(IN2, 0);
    ledcWrite(IN3, 0); ledcWrite(IN4, 0);
}

void MotorControl::driveFromJoystick(int ch0, int ch1) {
    int speed = map(ch1, 0, 200, -255, 255);
    int turn  = map(ch0, 0, 200, -255, 255);

    _motorA = constrain(speed + turn, -255, 255);
    _motorB = constrain(speed - turn, -255, 255);
}

void MotorControl::update() {
    if (_motorA > 0) { ledcWrite(IN1, _motorA); ledcWrite(IN2, 0); }
    else if (_motorA < 0) { ledcWrite(IN1, 0); ledcWrite(IN2, -_motorA); }
    else { ledcWrite(IN1, 0); ledcWrite(IN2, 0); }

    if (_motorB > 0) { ledcWrite(IN3, _motorB); ledcWrite(IN4, 0); }
    else if (_motorB < 0) { ledcWrite(IN3, 0); ledcWrite(IN4, -_motorB); }
    else { ledcWrite(IN3, 0); ledcWrite(IN4, 0); }
}
