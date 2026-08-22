#include <Wire.h>

#define NANO_ADDR 0x10
#define SDA_PIN   D2
#define SCL_PIN   D1

long leftTicks = 0;
long rightTicks = 0;

void setup() {
  Serial.begin(115200);
  delay(500);

  // I2C master on ESP8266
  Wire.begin(SDA_PIN, SCL_PIN);  // SDA, SCL

  Serial.println();
  Serial.println("=== ESP8266 I2C MASTER READY ===");
}

void loop() {
  static unsigned long t0 = 0;
  if (millis() - t0 >= 500) {   // poll every 0.5 sec
    t0 = millis();
    readEncoderTicks();
  }
}

// Request 8 bytes: 4 for left, 4 for right
void readEncoderTicks() {
  Wire.requestFrom(NANO_ADDR, (uint8_t)8);

  if (Wire.available() == 8) {
    uint8_t buf[8];
    for (int i = 0; i < 8; i++) {
      buf[i] = Wire.read();
    }

    memcpy(&leftTicks,  &buf[0], 4);
    memcpy(&rightTicks, &buf[4], 4);

    Serial.printf("ESP8266 -> Left: %ld   Right: %ld\n", leftTicks, rightTicks);
  } else {
    Serial.println("I2C read error: not enough bytes");
    while (Wire.available()) Wire.read();  // flush
  }
}
