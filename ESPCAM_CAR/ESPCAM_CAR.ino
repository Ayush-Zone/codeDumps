#include <WiFi.h>
#include "Camera.h"
#include "UdpReceiver.h"
#include "MotorControl.h"

const char* ssid = "ESP-Car";
const char* password = "12345678";

Camera cam;
UdpReceiver udpRx(8888);
int ch0, ch1, ch7;

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid, password);
    WiFi.setTxPower(WIFI_POWER_21dBm);
    Serial.print("AP IP: "); Serial.println(WiFi.softAPIP());

    udpRx.begin();
    MotorControl::begin();

    cam.begin();
}

void loop() {
    cam.handleStream(); // continuous MJPEG streaming

    if (udpRx.receive()) {
        ch0 = udpRx.getChannel(0);
        ch1 = udpRx.getChannel(1);
        ch7 = udpRx.getChannel(6);
        MotorControl::driveFromJoystick(ch0, ch1);
    }
}
