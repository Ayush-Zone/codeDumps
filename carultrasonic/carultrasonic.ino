#include "UltrasonicSensor.h"
#include "MotorControl.h"
#include "ServoScanner.h"


#define SERVO_PIN 8
#define TRIG_PIN 7
#define ECHO_PIN 6
#define IN1 2  // Motor A
#define IN2 3
#define IN3 4  // Motor B
#define IN4 5

MotorControl motor(IN1, IN2, IN3, IN4);
UltrasonicSensor ultrasonic(TRIG_PIN, ECHO_PIN);
ServoScanner scanner(SERVO_PIN);

void setup() {
  Serial.begin(9600);
  ultrasonic.begin();
  motor.begin();
  scanner.begin();
}


void loop() {

  int front = scanner.scanAt(90, ultrasonic.readDistanceCM());
  int left  = scanner.scanAt(150, ultrasonic.readDistanceCM());
  int right = scanner.scanAt(30, ultrasonic.readDistanceCM());

  Serial.print("Front: "); Serial.print(front);
  Serial.print(" | Left: "); Serial.print(left);
  Serial.print(" | Right: "); Serial.println(right);

  if (front < 15) {
    motor.stop(200);
    if (left > right)
      motor.turnLeft(500);
    else
      motor.turnRight(500);
  } else {
    motor.forward(50);
  }

  delay(100);
}
