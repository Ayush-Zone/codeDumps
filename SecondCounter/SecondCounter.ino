unsigned long previousMillis = 0;
const long interval = 1000; // 1 second
int counter = 0;

void setup() {
  Serial.begin(9600); // or 115200 depending on your board
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    Serial.println(counter);
    counter++;
  }
}
