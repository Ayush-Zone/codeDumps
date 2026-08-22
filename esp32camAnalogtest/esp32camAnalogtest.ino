const int analogInPin = 4;  // mq2 sensor analog out pin
int sensorValue = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  // read the analog in value:
  sensorValue = analogRead(analogInPin);

  // print the results to the Serial Monitor:
  Serial.print("sensor = ");
  Serial.println(sensorValue);

  delay(2);
}