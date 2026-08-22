#include "WiFiManager.h"
#include <NTPClient.h>
#include "UdpReceiver.h"

WiFiManager wifi;

// NTP client setup
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000);  // IST (UTC+5:30)

UdpReceiver udpRx(8888);

//RX channels
int R = 50;
int G = 255;
int B = 255;

// Define the RGB pins connected to MOSFET gates
int redPin = D6;
int greenPin = D5;
int bluePin = D7;

bool lightOn = false;

void setup() {
  Serial.begin(115200);
  wifi.begin();

  // Start NTP
  timeClient.begin();

  // Init UDP
  udpRx.begin();

  // Set pins as output
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  analogWriteRange(255);

  // Initialize with LED off
  analogWrite(redPin, 0);
  analogWrite(greenPin, 0);
  analogWrite(bluePin, 0);

  // Example: Cycle through colors
  setColor(255, 0, 0);  // Red
  delay(1000);
  setColor(0, 255, 0);  // Green
  delay(1000);
  setColor(0, 0, 255);  // Blue
  delay(1000);
  setColor(R, G, B);
  delay(1000);
  lightOn = true;
}

void loop() {
  wifi.loop();
  timeClient.update();

  Serial.printf("Values Red: %d, Green: %d Blue: %d     ", R, G, B);

  if (udpRx.receive()) {
    R = udpRx.getChannel(0);
    G = udpRx.getChannel(1);
    B = udpRx.getChannel(2);

    setColor(R, G, B);
    lightOn = (R + G + B > 0);

  } else {
    Serial.println(timeClient.getFormattedTime());
    // Turn on light at 9:00
    if (timeClient.getHours() == 9 && timeClient.getMinutes() == 0 && !lightOn) {
      setColor(R, G, B);  // light ON
      lightOn = true;
    }

    // Turn off light at 23:00
    if (timeClient.getHours() == 23 && timeClient.getMinutes() == 0 && lightOn) {
      setColor(0, 0, 0);  // turn off
      lightOn = false;
    }
  }

  delay(1);
}

// Set RGB color (values 0-255)
void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}