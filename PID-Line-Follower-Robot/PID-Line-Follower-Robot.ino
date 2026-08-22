bool lineLost = false;

int buzzerPin = 7;

int position;

// === IR Sensor Pins ===
const int irPins[5] = { A1, A2, A3, A4, A5 };  // Left to right IR sensor inputs

// === Motor Driver Pins (MX1616H - PWM on INx) ===
const int IN1 = 6;   // Left Motor PWM
const int IN2 = 9;   // Left Motor
const int IN3 = 10;  // Right Motor PWM
const int IN4 = 11;  // Right Motor

// === PID Control Parameters ===
float Kp = 120;
float Ki = 25;
float Kd = 15;

int baseSpeed = 160;  // Base motor speed (tune as needed)
float error = 0, lastError = 0, integral = 0;

void setup() {
  Serial.begin(9600);  // Start serial communication

  pinMode(2, INPUT);                            // Near ir Sensor
  attachInterrupt(0, BarrierDetected, RISING);  // Interrupt on pin 2

  // IR sensor setup
  for (int i = 0; i < 5; i++) pinMode(irPins[i], INPUT);

  // Motor driver pin setup
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(buzzerPin, OUTPUT);

  StopAllMotors();

  BeepMelody();
  delay(1000);
  countWithBuzzer();
}

void loop() {
  position = readLineSensor();  // Get line position from -2 to +2

  HandleLineLost();
  if (lineLost) return;

  error = position;
  integral += error;
  float derivative = error - lastError;
  float correction = Kp * error + Ki * integral + Kd * derivative;
  lastError = error;

  int leftSpeed = baseSpeed - correction;
  int rightSpeed = baseSpeed + correction;

  setMotorSpeeds(leftSpeed, rightSpeed);

  // === Serial Print Debug Info ===
  Serial.print("Sensors: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(digitalRead(irPins[i]));
    Serial.print(" ");
  }
  Serial.print(" | Pos: ");
  Serial.print(position);
  Serial.print(" | Err: ");
  Serial.print(error);
  Serial.print(" | Corr: ");
  Serial.print(correction);
  Serial.print(" | L: ");
  Serial.print(leftSpeed);
  Serial.print(" | R: ");
  Serial.println(rightSpeed);

  // delay(100);  // Slight delay for readability
}


int readLineSensor() {
  int weights[5] = { -2, -1, 0, 1, 2 };
  int sensor[5];
  int weightedSum = 0;
  int activeCount = 0;

  for (int i = 0; i < 5; i++) {
    sensor[i] = digitalRead(irPins[i]);  // 0 = line (black), 1 = background (white)
    if (sensor[i] == 0) {
      weightedSum += weights[i];
      activeCount++;
    }
  }

  if (activeCount == 0) return 0;  // Line lost, return neutral
  return weightedSum / activeCount;
}

void setMotorSpeeds(int left, int right) {
  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  // Left Motor Control
  if (left >= 0) {
    analogWrite(IN1, left);  // Forward
    digitalWrite(IN2, LOW);
  } else {
    analogWrite(IN2, -left);  // Reverse
    digitalWrite(IN1, LOW);
  }

  // Right Motor Control
  if (right >= 0) {
    analogWrite(IN3, right);  // Forward
    digitalWrite(IN4, LOW);
  } else {
    analogWrite(IN4, -right);  // Reverse
    digitalWrite(IN3, LOW);
  }
}

void BeepMelody() {
  int melody[] = { 440, 494, 523, 494, 440 };
  for (int i = 0; i < 5; i++) {
    tone(buzzerPin, melody[i], 150);
    delay(200);
  }
}

void countWithBuzzer() {
  // 1st beep - "1"
  tone(buzzerPin, 1000, 200);  // Frequency, Duration (ms)
  delay(600);

  // 2nd beep - "2"
  tone(buzzerPin, 1000, 200);
  delay(600);

  // 3rd beep - "3"
  tone(buzzerPin, 1000, 200);
  delay(600);

  noTone(buzzerPin);
}

bool allSensorsWhite() {
  for (int i = 0; i < 5; i++) {
    if (digitalRead(irPins[i]) == 0) return false;  // Found line
  }
  return true;  // All are white
}

void StopAllMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void BarrierDetected() {
  while (digitalRead(2) == HIGH) {
    StopAllMotors();
  }
}

void HandleLineLost() {
  if (position == 0 && allSensorsWhite()) {
    lineLost = true;
  } else {
    lineLost = false;
  }

  if (lineLost) {
    // Try to recover by turning in the last known direction
    if (lastError > 0) {
      setMotorSpeeds(-200, 200);  // Spin right
    } else {
      setMotorSpeeds(200, -200);  // Spin left
    }
  }
}
