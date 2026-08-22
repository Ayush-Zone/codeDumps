#include <WiFi.h>
#include <WebServer.h>
#include "Camera.h"
#include "MotorControl.h"

const char* ssid = "ESP-Car";
const char* password = "12345678";

WebServer server(80);
Camera cam(&server);
MotorControl motors;

void setup() {
  Serial.begin(115200);

  WiFi.softAP(ssid, password);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  cam.setup();
  motors.begin();

  server.on("/move", HTTP_GET, []() {
    int x = server.arg("x").toInt();
    int y = server.arg("y").toInt();
    int ch0 = map(x, -100, 100, 0, 200);
    int ch1 = map(y, -100, 100, 0, 200);
    motors.driveFromJoystick(ch0, ch1);
    server.send(200, "text/plain", "OK");
  });
}

void loop() {
  server.handleClient();
  motors.update();

  unsigned long lastPrint = 0;
  // --- Print PSRAM info every second ---
  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    if (psramFound()) {
      Serial.printf("PSRAM Total: %d, Free: %d\n", ESP.getPsramSize(), ESP.getFreePsram());
    }
  }
}
