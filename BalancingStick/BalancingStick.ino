#include <Wire.h>
#include <I2Cdev.h>
#include <MPU6050.h>

MPU6050 mpu;

const int IN1 = 5;
const int IN2 = 3;

// PID parameters (tune as needed)
float Kp = 45.0;
float Ki = 2.5;
float Kd = 15.0;

float setPoint = 0.0;  // Target angle (upright)
float error, lastError = 0;
float integral = 0, derivative;
float output;

unsigned long lastTime;
float elapsedTime;

// Complementary filter variables
float angle = 0;
float accelAngle, gyroRate;

void setup() {
  Wire.begin();
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed");
    while (1)
      ;
  }

  Serial.println("MPU6050 connected. Balancing...");
  delay(2000);  // Stabilize
  lastTime = millis();
}

void loop() {
  updateAngle();

  // --- PID computation ---
  error = setPoint - angle;
  unsigned long currentTime = millis();
  elapsedTime = (currentTime - lastTime) / 1000.0;
  integral += error * elapsedTime;
  derivative = (error - lastError) / elapsedTime;

  output = Kp * error + Ki * integral + Kd * derivative;
  output = constrain(output, -255, 255);

  setMotorSpeed(output);

  lastError = error;
  lastTime = currentTime;

  // Debug print
  Serial.print("Angle: ");
  Serial.print(angle);
  Serial.print(" | PID: ");
  Serial.println(output);

  // delay(10);  // 100Hz control loop
}

void updateAngle() {
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  accelAngle = atan2(ax, az) * 180 / PI;
  gyroRate = gy / 131.0;

  static float previousAngle = 0;
  float dt = 0.01;  // 10 ms = 100 Hz
  angle = 0.98 * (previousAngle + gyroRate * dt) + 0.02 * accelAngle;
  previousAngle = angle;
}

void setMotorSpeed(float speed) {
  if (speed > 0) {
    analogWrite(IN1, speed);
    digitalWrite(IN2, LOW);
  } else if (speed < 0) {
    digitalWrite(IN1, LOW);
    analogWrite(IN2, -speed);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
}
