#ifndef IRSENSOR_H
#define IRSENSOR_H

#include <Arduino.h>

class IRSensor {
  public:
    IRSensor(const int pins[5], const int minVals[5], const int maxVals[5]);
    void begin();                    // Setup pins
    void readSensors();             // Read raw sensor values
    void printRaw();                // Print raw values
    void printNormalized();         // Print normalized values
    void getNormalized(int output[5]); // Copy normalized values into provided array

  private:
    int sensorPins[5];
    int sensorValues[5];
    int sensorMin[5];
    int sensorMax[5];
    int normalizeSensor(int raw, int minVal, int maxVal);
};

#endif
