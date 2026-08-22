void setup() {
  pinMode(13, OUTPUT);                                               // Onboard LED
  pinMode(2, INPUT);                                                 // IR sensor on pin 2
  attachInterrupt(0, LineLost, FALLING);  // Interrupt on pin 2
  Serial.begin(9600);
}

void loop() {
  digitalWrite(13, HIGH);
  delay(500);
  digitalWrite(13, LOW);
  delay(500);
}

void LineLost() {
  Serial.println("Barrier Detected");
  if (digitalRead(2) == LOW) {
    digitalWrite(13, LOW);  // Turn off LED
    while (digitalRead(2) == LOW);
  }
  
}
