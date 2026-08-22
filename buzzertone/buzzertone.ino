int buzzerPin = 7;

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  Serial.println("Tone7");
  BeepMelody();
  delay(2000);
}


void BeepMelody() {
  int melody[] = {440, 494, 523, 494, 440};
  for (int i = 0; i < 5; i++) {
    tone(buzzerPin, melody[i], 150);
    delay(200);
  }
}


