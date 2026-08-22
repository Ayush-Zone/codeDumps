#include "IRSensor.h"

// === IR Sensor Configuration ===
const int sensorPins[5] = { A1, A2, A3, A4, A5 };  // Right to Left
const int sensorMin[5] = { 48, 199, 70, 278, 271 };
const int sensorMax[5] = { 983, 988, 977, 988, 984 };

IRSensor ir(sensorPins, sensorMin, sensorMax);

// === Motor Pins ===
const int IN1 = 3;  // Right Motor PWM
const int IN2 = 5;  // Right Motor Direction
const int IN3 = 6;  // Left Motor PWM
const int IN4 = 9;  // Left Motor Direction

// === PID Parameters ===
float Kp = 3.0;
float Ki = 0.001;
float Kd = 5.4;
float error = 0, previousError = 0, integral = 0;

// === Control Settings ===
int baseSpeed = 80;
int maxSpeed = 120;
int frontThreshold = 30;
int diagThreshold = 50;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(2, OUTPUT);

  ir.begin();
  Serial.begin(9600);
  delay(3000);
}

void loop() {
  int IR[5];
  ir.readSensors();
  ir.getNormalized(IR);

  // Print normalized IR sensor values
  // Serial.print("IR[Left, F-Left, Front, F-Right, Right]: ");
  // for (int i = 4; i >= 0; i--) {
  //   Serial.print(IR[i]);
  //   Serial.print(" ");
  // }

  // Composite inputs
  float leftComposite = 0.4 * IR[4] + 0.6 * IR[3];
  float rightComposite = 0.4 * IR[0] + 0.6 * IR[1];
  error = leftComposite - rightComposite;

  // Serial.print("| Error: ");
  // Serial.print(error);
  // Serial.print(" --> ");

  // === Obstacle Avoidance Logic ===
  if (IR[2] > frontThreshold && IR[1] >= 20 && IR[3] >= 20) {
    digitalWrite(2, HIGH);
    // Serial.println("Action: STOP + TURN (Front Blocked)");
    stopBot();
    delay(1);
    setMotorSpeeds(-100, -100);
    delay(100);
    stopBot();
    if (IR[0] < IR[4]) {
      // Serial.println("Turning Right");
      turnRight();
    } else {
      // Serial.println("Turning Left");
      turnLeft();
    }

  } else {
    digitalWrite(2, LOW);
    // Serial.print("Action: PID Wall Following       ");
    followWallPID(error);
  }

  delay(1);
}

// === Core Functions ===

void followWallPID(float error) {
  if (abs(error) < 30) {
    integral += error;
    integral = constrain(integral, -300, 300);
  } else {
    integral = 0;  // reset if turning hard
  }

  float derivative = error - previousError;
  float correction = Kp * error + Ki * integral + Kd * derivative;
  previousError = error;

  int leftSpeed = baseSpeed + correction;
  int rightSpeed = baseSpeed - correction;

  // Serial.print("PID Correction: ");
  // Serial.print(correction);
  // Serial.print(" | L: ");
  // Serial.print(leftSpeed);
  // Serial.print(" R: ");
  // Serial.println(rightSpeed);

  setMotorSpeeds(leftSpeed, rightSpeed);
}

void setMotorSpeeds(int left, int right) {
  left = constrain(left, -maxSpeed, maxSpeed);
  right = constrain(right, -maxSpeed, maxSpeed);

  if (right >= 0 && right < 80) right = 80;
  if (right < 0 && right > -80) right = -80;
  if (left >= 0 && left < 80) left = 80;
  if (left < 0 && left > -80) left = -80;


  // === Right Motor ===
  if (right >= 0) {
    analogWrite(IN1, right);
    digitalWrite(IN2, LOW);
  } else {
    analogWrite(IN2, -right);
    digitalWrite(IN1, LOW);
  }

  // === Left Motor ===
  if (left >= 0) {
    analogWrite(IN3, left);
    digitalWrite(IN4, LOW);
  } else {
    analogWrite(IN4, -left);
    digitalWrite(IN3, LOW);
  }
}

void turnLeft() {
  // Serial.println("Hard Turn Left");
  setMotorSpeeds(-120, 120);
  delay(50);
  previousError = 0;
  integral = 0;
}

void turnRight() {
  // Serial.println("Hard Turn Right");
  setMotorSpeeds(120, -120);
  delay(50);
  previousError = 0;
  integral = 0;
}

void stopBot() {
  analogWrite(IN1, 0);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, 0);
}
