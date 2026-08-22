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

int step_index = 0;

// 8-step half-step sequence
int steps[8][4] = {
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

  digitalWrite(IN1, steps[step_index][0]);
  digitalWrite(IN2, steps[step_index][1]);
  digitalWrite(IN3, steps[step_index][2]);
  digitalWrite(IN4, steps[step_index][3]);

  delay(1);
}

// -----------------------------------------------------------
// FUNCTION: Rotate slowly until magnet detected (Homing)
// -----------------------------------------------------------
void findHome() {
  Serial.println("Finding 0-degree magnet...");

  while (digitalRead(HALL_PIN) == HIGH) {  // HIGH = no magnet
    stepMotor(-1);  // rotate CW until magnet found
    delay(2);
  }

  Serial.println("Home found!");
  delay(200);

  // Optionally move a few steps forward to avoid re-trigger
  for (int i = 0; i < 170; i++) stepMotor(-1);
  delay(1000);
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

  // -------- Find 0-degree position --------
  findHome();
}

// -----------------------------------------------------------
// LOOP
// -----------------------------------------------------------
void loop() {

  // ---- Full rotation CW (4096 steps) ----
  for (int i = 0; i < 4096; i++) {
    stepMotor(-1);
  }

  delay(100);

  // ---- Full rotation CCW (4096 steps) ----
  for (int i = 0; i < 4096; i++) {
    stepMotor(1);
  }

  delay(100);
}
