// Pins for ESP8266
#define IN1 D1
#define IN2 D2
#define IN3 D3
#define IN4 D4

int step_index = 0;

// 8-step half-stepping sequence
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

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void stepMotor(int dir) {
  step_index += dir;
  if (step_index > 7) step_index = 0;
  if (step_index < 0) step_index = 7;

  digitalWrite(IN1, steps[step_index][0]);
  digitalWrite(IN2, steps[step_index][1]);
  digitalWrite(IN3, steps[step_index][2]);
  digitalWrite(IN4, steps[step_index][3]);

  delay(1); // speed (smaller = faster)
}

void loop() {
  // rotate clockwise
  for (int i = 0; i < 4096; i++) stepMotor(1); // 1 rotation

  delay(100);

  // rotate counter-clockwise
  for (int i = 0; i < 4096; i++) stepMotor(-1); // 1 rotation

  delay(100);
}
