// ----------------------
// Stepper Pins (ESP8266)
// ----------------------
#define IN1 D1
#define IN2 D2
#define IN3 D3
#define IN4 D4

// ----------------------
// Hall Sensor
// ----------------------
#define HALL_PIN D5   // A3144 OUT pin

// ----------------------
// VL53L0X (Adafruit) on custom I2C
// ----------------------
#include <Wire.h>
#include "Adafruit_VL53L0X.h"

#define SDA_PIN D6   // GPIO12
#define SCL_PIN D7   // GPIO13

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

int step_index = 0;

// 8-step half-step sequence
int steps_arr[8][4] = {
  {1,0,0,0},
  {1,1,0,0},
  {0,1,0,0},
  {0,1,1,0},
  {0,0,1,0},
  {0,0,1,1},
  {0,0,0,1},
  {1,0,0,1}
};

void stepMotor(int dir) {
  step_index += dir;
  if (step_index > 7) step_index = 0;
  if (step_index < 0) step_index = 7;

  digitalWrite(IN1, steps_arr[step_index][0]);
  digitalWrite(IN2, steps_arr[step_index][1]);
  digitalWrite(IN3, steps_arr[step_index][2]);
  digitalWrite(IN4, steps_arr[step_index][3]);

  delayMicroseconds(1400);   // smooth speed
}

// -----------------------------------------------------------
// FIND HOME USING A3144
// -----------------------------------------------------------
void findHome() {
  Serial.println("Finding 0-degree magnet...");

  while (digitalRead(HALL_PIN) == HIGH) {  
    stepMotor(1);   // rotate CCW (based on your wiring)
  }

  Serial.println("Home found!");
  delay(200);

  // Move slightly out of magnetic zone
  for (int i = 0; i < 10; i++) stepMotor(1);
  delay(200);
}

// -----------------------------------------------------------
// READ EVERY DEGREE & OUTPUT angle,distance
// -----------------------------------------------------------
void scan360(int dir) {
  const int stepsPerDeg = 11;  // ~4096/360

  if (dir == -1) {
    // -----------------------
    // CLOCKWISE (0 → 359)
    // -----------------------
    for (int angle = 0; angle < 180; angle++) {

      // Move stepper
      for (int s = 0; s < stepsPerDeg; s++)
        stepMotor(dir);

      // Read VL53L0X
      VL53L0X_RangingMeasurementData_t measure;
      lox.rangingTest(&measure, false);
      int dist = (measure.RangeStatus != 4) ? measure.RangeMilliMeter : 0;

      // Send: 0,1,2,...359
      Serial.print(angle);
      Serial.print(",");
      Serial.println(dist);
    }
  }

  else {
    // -----------------------
    // COUNTER-CLOCKWISE (359 → 0)
    // -----------------------
    for (int angle = 179; angle >= 0; angle--) {

      // Move stepper
      for (int s = 0; s < stepsPerDeg; s++)
        stepMotor(dir);

      // Read VL53L0X
      VL53L0X_RangingMeasurementData_t measure;
      lox.rangingTest(&measure, false);
      int dist = (measure.RangeStatus != 4) ? measure.RangeMilliMeter : 0;

      // Send: 359,358,...,0
      Serial.print(angle);
      Serial.print(",");
      Serial.println(dist);
    }
  }
}


// -----------------------------------------------------------
// SETUP
// -----------------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(HALL_PIN, INPUT_PULLUP);

  // --- Custom I2C for Adafruit library ---
  Wire.begin(SDA_PIN, SCL_PIN);
  delay(50);

  Serial.println("Starting VL53L0X...");
  if (!lox.begin()) {
    Serial.println("Failed to boot VL53L0X");
    while (1);
  }
  Serial.println("VL53L0X Ready\n");

  // Do homing
  findHome();
}

// -----------------------------------------------------------
// LOOP
// -----------------------------------------------------------
void loop() {

  // CW scan
  scan360(-1);
  delay(200);

  // CCW scan
  scan360(1);
  delay(200);
}
