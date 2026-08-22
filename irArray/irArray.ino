// Define sensor input pins
const int sensorPins[5] = {A1,A2,A3,A4,A5};
int sensorValues[5];

void setup() {
  Serial.begin(9600); // Start serial monitor

  // Set sensor pins as input
  for (int i = 0; i < 5; i++) {
    pinMode(sensorPins[i], INPUT);
  }
}

void loop() {
  // Read all 5 sensors
  for (int i = 0; i < 5; i++) {
    sensorValues[i] = digitalRead(sensorPins[i]);
  }

  // Print sensor values
  Serial.print("Sensors: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(sensorValues[i]);
    Serial.print(" ");
  }
  Serial.println();

  delay(200); // Delay for stability
}
