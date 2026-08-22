const int analogInPin = A0;

int sensorValue = 0;
int threshold = 500;  // adjust after testing

void setup() {
  Serial.begin(9600);
}

void loop() {
  sensorValue = analogRead(analogInPin);

  Serial.print("Sensor = ");
  Serial.println(sensorValue);

  if(sensorValue > threshold) {
    Serial.println("🔥 FIRE DETECTED!");
  } else {
    Serial.println("No fire");
  }

  delay(200);
}