// ===== FINAL ENCODER TEST CODE FOR ESP8266 =====
// Using GPIO0 (Left) and GPIO2 (Right)

const int encLeftPin  = 0;
const int encRightPin = 2;

volatile long leftTicks = 0;
volatile long rightTicks = 0;

volatile unsigned long lastTimeL = 0;
volatile unsigned long lastTimeR = 0;

const unsigned long MIN_PULSE_US = 1500;   // minimum 1.5 ms pulse width

void IRAM_ATTR leftISR() {
  unsigned long now = micros();
  if (digitalRead(encLeftPin) == HIGH) {      // rising edge only
    if (now - lastTimeL > MIN_PULSE_US) {     // filter noise / falling edge
      leftTicks++;
      lastTimeL = now;
    }
  }
}

void IRAM_ATTR rightISR() {
  unsigned long now = micros();
  if (digitalRead(encRightPin) == HIGH) {
    if (now - lastTimeR > MIN_PULSE_US) {
      rightTicks++;
      lastTimeR = now;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(encLeftPin, INPUT_PULLUP);
  pinMode(encRightPin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(encLeftPin), leftISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encRightPin), rightISR, CHANGE);

  Serial.println();
  Serial.println("=== ENCODER TEST READY ===");
  Serial.println("Rotate wheel → See pulse count");
  Serial.println("------------------------------");
}

void loop() {
  static unsigned long t0 = 0;

  if (millis() - t0 >= 500) {   // print every 0.5 sec
    t0 = millis();

    Serial.printf("Left: %ld   Right: %ld\n", leftTicks, rightTicks);
  }
}
