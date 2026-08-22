#include "PS2Controller.h"

// Define controller pins
#define PS2_DAT 12
#define PS2_CMD 11
#define PS2_SEL 10
#define PS2_CLK 13

PS2Controller ps2(PS2_DAT, PS2_CMD, PS2_SEL, PS2_CLK);

void setup() {
  Serial.begin(9600);
  ps2.begin();
}

void loop() {
  ps2.read();

  if (!ps2.isConnected()) {
    Serial.println("Controller not responding.");
    delay(500);
    return;
  }

  uint16_t buttons = ps2.getButtons();

  Serial.print("Pressed Buttons: ");
  if (!(buttons & (1 << 0))) Serial.print("Select ");
  if (!(buttons & (1 << 1))) Serial.print("L3 ");
  if (!(buttons & (1 << 2))) Serial.print("R3 ");
  if (!(buttons & (1 << 3))) Serial.print("Start ");
  if (!(buttons & (1 << 4))) Serial.print("Up ");
  if (!(buttons & (1 << 5))) Serial.print("Right ");
  if (!(buttons & (1 << 6))) Serial.print("Down ");
  if (!(buttons & (1 << 7))) Serial.print("Left ");
  if (!(buttons & (1 << 8))) Serial.print("L2 ");
  if (!(buttons & (1 << 9))) Serial.print("R2 ");
  if (!(buttons & (1 << 10))) Serial.print("L1 ");
  if (!(buttons & (1 << 11))) Serial.print("R1 ");
  if (!(buttons & (1 << 12))) Serial.print("Triangle ");
  if (!(buttons & (1 << 13))) Serial.print("Circle ");
  if (!(buttons & (1 << 14))) Serial.print("Cross ");
  if (!(buttons & (1 << 15))) Serial.print("Square ");
  

  Serial.print("LX: ");
  Serial.print(ps2.getLX());
  Serial.print(" LY: ");
  Serial.print(ps2.getLY());
  Serial.print(" RX: ");
  Serial.print(ps2.getRX());
  Serial.print(" RY: ");
  Serial.println(ps2.getRY());

  delay(2);
}
