#include <Arduino.h>
#define in1 2  // Motor A
#define in2 3
#define in3 4  // Motor B
#define in4 5

int speed = 80;

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  forward(2000);
}

void forward(int duration) {
  analogWrite(in1, speed);
  analogWrite(in2, 0);
  analogWrite(in3, speed);
  analogWrite(in4, 0);
  delay(duration);
}

void loop(){}

