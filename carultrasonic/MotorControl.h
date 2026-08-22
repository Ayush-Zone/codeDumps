#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

class MotorControl {
  private:
    int in1, in2, in3, in4;

  public:
    MotorControl(int IN1, int IN2, int IN3, int IN4);
    void begin();
    
    void forward(int duration);
    void backward(int duration);
    void turnLeft(int duration);
    void turnRight(int duration);
    void stop(int duration);

    void moveRaw(bool m1a, bool m1b, bool m2a, bool m2b);
};

#endif
