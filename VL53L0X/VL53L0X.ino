#include <Wire.h>
#include "Adafruit_VL53L0X.h"

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

void setup() {
  Serial.begin(115200);

  // Required for ESP8266 (D2 = SDA, D1 = SCL)
  Wire.begin(D2, D1);
  delay(10);

  Serial.println("Adafruit VL53L0X Test");

  if (!lox.begin()) {
    Serial.println("Failed to find VL53L0X sensor!");
    while (1);
  }

  Serial.println("VL53L0X Ready\n");
}

void loop() {
  VL53L0X_RangingMeasurementData_t measure;

  lox.rangingTest(&measure, false);

  if (measure.RangeStatus != 4) {  
    Serial.print("Distance (mm): ");
    Serial.println(measure.RangeMilliMeter);
  } else {
    Serial.println("Out of range");
  }

  delay(100);
}
