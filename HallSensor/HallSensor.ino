#define HALL_PIN D5   // GPIO14

void setup() {
  Serial.begin(115200);
  pinMode(HALL_PIN, INPUT);
}

void loop() {
  int val = digitalRead(HALL_PIN);

  if (val == LOW) {
    Serial.println("MAGNET DETECTED");
  } else {
    Serial.println("NO MAGNET");
  }

  delay(200);
}
