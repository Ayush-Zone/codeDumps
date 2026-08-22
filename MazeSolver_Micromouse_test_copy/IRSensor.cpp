#include "IRSensor.h"

IRSensor::IRSensor(const int pins[5], const int minVals[5], const int maxVals[5]) {
  for (int i = 0; i < 5; i++) {
    sensorPins[i] = pins[i];
    sensorMin[i] = minVals[i];
    sensorMax[i] = maxVals[i];
  }
}

void IRSensor::begin() {
  for (int i = 0; i < 5; i++) {
    pinMode(sensorPins[i], INPUT);
  }
}

void IRSensor::readSensors() {
  for (int i = 0; i < 5; i++) {
    sensorValues[i] = analogRead(sensorPins[i]);
  }
}

int IRSensor::normalizeSensor(int raw, int minVal, int maxVal) {
  int val = map(raw, minVal, maxVal, 0, 100);
  return constrain(val, 0, 100);
}

void IRSensor::printRaw() {
  Serial.print("Raw: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(sensorValues[i]);
    Serial.print(" ");
  }
  Serial.println();
}

void IRSensor::printNormalized() {
  Serial.print("Normalized: ");
  for (int i = 0; i < 5; i++) {
    int norm = normalizeSensor(sensorValues[i], sensorMin[i], sensorMax[i]);
    Serial.print(norm);
    Serial.print(" ");
  }
  Serial.println();
}

void IRSensor::getNormalized(int output[5]) {
  for (int i = 0; i < 5; i++) {
    output[i] = normalizeSensor(sensorValues[i], sensorMin[i], sensorMax[i]);
  }
}
