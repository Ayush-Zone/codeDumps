#ifndef CAR_DANCE_H
#define CAR_DANCE_H

#include <Arduino.h>

class CarDance {
public:
  static void begin(int ledFrontPin, int ledBackPin);
  static void update();          // Call repeatedly from loop
  static void start();           // Trigger dance mode
  static void stop();            // End dance mode
  static bool isActive();        // Returns whether dancing is active

private:
  static bool active;
  static unsigned long lastActionTime;
  static int step;
  static int ledFront;
  static int ledBack;

  static void performStep();
};

#endif
