// Sensor Pins
const int sensorPins[5] = {A1, A2, A3, A4, A5};
int sensorValues[5];

// Calibration storage
int sensorMin[5];
int sensorMax[5];

void setup() {
  Serial.begin(9600);

  // Initialize min/max with extreme values
  for (int i = 0; i < 5; i++) {
    sensorMin[i] = 1023;
    sensorMax[i] = 0;
    pinMode(sensorPins[i], INPUT);
  }

  // Calibration phase
  Serial.println("Calibrating sensors... Move your mouse over white and black surface or near walls.");
  for (int t = 0; t < 400; t++) { // Adjust duration as needed
    for (int i = 0; i < 5; i++) {
      int val = analogRead(sensorPins[i]);

      if (val < sensorMin[i]) sensorMin[i] = val;
      if (val > sensorMax[i]) sensorMax[i] = val;
    }
    delay(20);
  }

  // Show calibration results
  Serial.println("Calibration done.");
  delay(1000);
  for (int i = 0; i < 5; i++) {
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(": Min=");
    Serial.print(sensorMin[i]);
    Serial.print(" Max=");
    Serial.println(sensorMax[i]);
  }
  delay(5000);
}

void loop() {
  int normalized[5];

  // Read and normalize sensor values
  for (int i = 0; i < 5; i++) {
    int raw = analogRead(sensorPins[i]);
    normalized[i] = map(raw, sensorMin[i], sensorMax[i], 0, 100);
    normalized[i] = constrain(normalized[i], 0, 100);
  }

  // Print normalized values
  Serial.print("Normalized: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(normalized[i]);
    Serial.print(" ");
  }
  Serial.println();

  delay(10);
}
