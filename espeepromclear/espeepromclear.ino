#include <EEPROM.h>

#define EEPROM_SIZE 4096  // You can change this to 4096 depending on your needs

void setup() {
  Serial.begin(115200);
  EEPROM.begin(EEPROM_SIZE);

  // Clear EEPROM
  for (int i = 0; i < EEPROM_SIZE; i++) {
    EEPROM.write(i, 0xFF); // 0xFF is the erased state for flash
  }

  EEPROM.commit(); // Save changes to flash

  Serial.println("EEPROM has been cleared.");
}

void loop() {
  // Do nothing
}
