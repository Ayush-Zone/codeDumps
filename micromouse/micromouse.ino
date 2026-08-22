#include "IRSensor.h"

// === Motor Pins ===
const int IN1 = 3;  // Right Motor Forward
const int IN2 = 5;  // Right Motor Reverse
const int IN3 = 6;  // Left Motor Forward
const int IN4 = 9;  // Left Motor Reverse

// === Sensor Pins ===
const int sensorPins[5] = { A1, A2, A3, A4, A5 };
const int minVals[5] = { 48, 199, 70, 278, 271 };
const int maxVals[5] = { 983, 988, 977, 988, 984 };

IRSensor ir(sensorPins, minVals, maxVals);

// === PID Constants ===
float Kp = 1;
float Ki = 0.1;
float Kd = 1;

// === PID Variables ===
float error = 0;
float lastError = 0;
float integral = 0;
float correction = 0;

// === Speed Settings ===
const int baseSpeed = 100;
const int maxSpeed = 255;
const int frontObstacleThreshold = 50;

int irValues[5];

void setup() {
  Serial.begin(9600);
  ir.begin();

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.println("Micromouse Obstacle Avoidance Starting...");
  delay(3000);  // Wait before starting
}

void loop() {
  ir.readSensors();
  ir.getNormalized(irValues);

  // === PID Control ===
  error = irValues[0] - irValues[4];
  integral += error;
  integral = constrain(integral, -100, 100);  // Anti-windup
  float derivative = error - lastError;
  correction = Kp * error + Ki * integral + Kd * derivative;
  lastError = error;

  // === Debug Output ===
  DebugOutput();

  // === Obstacle Too Close in Front ===
  if (irValues[2] > frontObstacleThreshold) {
    Serial.println("Obstacle ahead! Reversing and turning...");

    // Reverse a bit
    setMotorSpeeds(-150, -150);
    delay(300);

    setMotorSpeeds(150, -150);  // Turn in place
    delay(200);

    // Turn in place until front clears, with timeout
    unsigned long startTime = millis();
    const unsigned long timeout = 2000;  // 2 seconds

    while (millis() - startTime < timeout) {
      ir.readSensors();
      ir.getNormalized(irValues);

      if (irValues[2] <= frontObstacleThreshold) {
        break;  // Front is clear
      }

      setMotorSpeeds(150, -150);  // Turn in place
    }

    stopMotors();
    delay(500);
    return;
  }

  // === Normal PID Forward Movement ===
  int leftSpeed = baseSpeed - correction;
  int rightSpeed = baseSpeed + correction;

  setMotorSpeeds(leftSpeed, rightSpeed);

}

void setMotorSpeeds(int left, int right) {
  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  // === Right Motor (IN1 = 3, IN2 = 5) ===
  if (right >= 0) {
    right = constrain(right, 80, 255);
    analogWrite(IN1, right);
    digitalWrite(IN2, LOW);
  } else {
    right = constrain(right, -80, -255);
    analogWrite(IN2, -right);
    digitalWrite(IN1, LOW);
  }

  // === Left Motor (IN3 = 6, IN4 = 9) ===
  if (left >= 0) {
    left = constrain(left, 80, 255);
    analogWrite(IN3, left);
    digitalWrite(IN4, LOW);
  } else {
    left = constrain(left, -80, -255);
    analogWrite(IN4, -left);
    digitalWrite(IN3, LOW);
  }
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void DebugOutput() {
  Serial.print("IR: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(irValues[i]);
    Serial.print(" ");
  }
  Serial.print("| Err: ");
  Serial.print(error);
  Serial.print(" | Corr: ");
  Serial.println(correction);
}
