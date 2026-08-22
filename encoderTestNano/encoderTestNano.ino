// ===== FINAL ENCODER TEST CODE FOR ARDUINO NANO =====
// Left Encoder  -> D3 (INT1)
// Right Encoder -> D2 (INT0)

const int encLeftPin  = 3;
const int encRightPin = 2;

volatile long leftTicks  = 0;
volatile long rightTicks = 0;

volatile unsigned long lastTimeL = 0;
volatile unsigned long lastTimeR = 0;

const unsigned long MIN_PULSE_US = 1500;   // 1.5 ms noise filter

// ================= LEFT ISR =================
void leftISR() {
  unsigned long now = micros();
  if (digitalRead(encLeftPin) == HIGH) {        // rising edge
    if (now - lastTimeL > MIN_PULSE_US) {
      leftTicks++;
      lastTimeL = now;
    }
  }
}

// ================= RIGHT ISR =================
void rightISR() {
  unsigned long now = micros();
  if (digitalRead(encRightPin) == HIGH) {
    if (now - lastTimeR > MIN_PULSE_US) {
      rightTicks++;
      lastTimeR = now;
    }
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(encLeftPin, INPUT_PULLUP);
  pinMode(encRightPin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(encLeftPin),  leftISR,  CHANGE);
  attachInterrupt(digitalPinToInterrupt(encRightPin), rightISR, CHANGE);

  Serial.println();
  Serial.println("=== ENCODER TEST READY (ARDUINO NANO) ===");
  Serial.println("Rotate wheel → See pulse count");
  Serial.println("---------------------------------------");
}

// ================= LOOP =================
void loop() {
  static unsigned long t0 = 0;

  if (millis() - t0 >= 500) {   // print every 0.5 sec
    t0 = millis();

    Serial.print("Left: ");
    Serial.print(leftTicks);
    Serial.print("   Right: ");
    Serial.println(rightTicks);
  }
}
