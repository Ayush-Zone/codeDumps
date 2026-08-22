#ifndef MAVLINK_TELEMETRY_H
#define MAVLINK_TELEMETRY_H

#include <SoftwareSerial.h>
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <MAVLink.h>

class MavlinkTelemetry {
public:
  MavlinkTelemetry(uint8_t rxPin, uint8_t txPin, uint32_t baud, const IPAddress& targetIP, uint16_t targetPort);
  void begin();
  void update();

private:
  SoftwareSerial _mavSerial;
  WiFiUDP _udp;
  IPAddress _targetIP;
  uint16_t _targetPort;

  void handleMessage(const mavlink_message_t& msg);
};

#endif
