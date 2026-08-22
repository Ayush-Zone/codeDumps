/*
 * This Arduino Nano code was developed by newbiely.com
 *
 * This Arduino Nano code is made available for public use without any restriction
 *
 * For comprehensive instructions and wiring diagrams, please visit:
 * https://newbiely.com/tutorials/arduino-nano/arduino-nano-oled
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_WIDTH 128 // OLED display width,  in pixels
#define OLED_HEIGHT 64 // OLED display height, in pixels

// declare an SSD1306 display object connected to I2C
Adafruit_SSD1306 lcd(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(9600);

  // initialize OLED display with address 0x3C for 128x64
  if (!lcd.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    while (true);
  }

  delay(100);         // wait for initializing
  lcd.clearDisplay(); // clearDisplay display

                // show on OLED
}




void loop() {





// alphabet printing
for(int i=0; i<255;i++){
  char a = i;
  delay(100);         // wait for initializing
  lcd.clearDisplay(); // clearDisplay display

  lcd.setTextSize(3);          // text size
  lcd.setTextColor(WHITE);     // text color
  lcd.setCursor(0, 10);        // position to display
  lcd.println(a); // text to display
  lcd.display();               // show on OLED

  a = i + 1;
}



}
