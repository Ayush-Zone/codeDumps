#include <ESP8266WiFi.h>
#include "MotorControl.h"
#include "UdpReceiver.h"
#include "CarDance.h"

int LED_FRONT = 2;
int LED_BACK = 0;
int ch7;

const char* ssid = "ESP-Car";
const char* password = "12345678";

UdpReceiver udpRx(8888);

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  CarDance::begin(LED_FRONT, LED_BACK);
  udpRx.begin();
  MotorControl::begin();

  // Setup LED pins
  pinMode(LED_FRONT, OUTPUT);
  pinMode(LED_BACK, OUTPUT);

  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_FRONT, HIGH);
    digitalWrite(LED_BACK, LOW);
    delay(200);

    digitalWrite(LED_FRONT, LOW);
    digitalWrite(LED_BACK, HIGH);
    delay(200);
  }
  // Turn both on after flashing
  digitalWrite(LED_FRONT, HIGH);
  digitalWrite(LED_BACK, HIGH);
}

void loop() {
  if (udpRx.receive()) {
    int ch0 = udpRx.getChannel(0);
    int ch1 = udpRx.getChannel(1);
    ch7 = udpRx.getChannel(6);

    if (ch7 == 200) {
      if (!CarDance::isActive()) {
        CarDance::start();
      }
    } else {
      if (CarDance::isActive()) {
        CarDance::stop();
      } else {
        MotorControl::driveFromJoystick(ch0, ch1);
      }
    }
  }

  CarDance::update();
  delay(1);

  Serial.println(ch7);

}
