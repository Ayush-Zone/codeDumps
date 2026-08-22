#ifndef SERVO_SCANNER_H
#define SERVO_SCANNER_H

#include <Servo.h>

class ServoScanner {
  private:
    Servo servo;
    int pin;
    int currentAngle;

  public:
    ServoScanner(int servoPin);
    void begin();
    void rotateTo(int angle);
    int scanAt(int angle, long dis);  // Inject ultrasonic function
    int getCurrentAngle();
};

#endif
