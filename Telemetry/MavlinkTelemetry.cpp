#include "MavlinkTelemetry.h"

MavlinkTelemetry::MavlinkTelemetry(uint8_t rxPin, uint8_t txPin, uint32_t baud, const IPAddress& targetIP, uint16_t targetPort)
  : _mavSerial(rxPin, txPin), _targetIP(targetIP), _targetPort(targetPort) {
  _mavSerial.begin(baud);
}

void MavlinkTelemetry::begin() {
  _udp.begin(_targetPort);  // optional, if listening
}

void MavlinkTelemetry::update() {
  static mavlink_message_t msg;
  static mavlink_status_t status;

  while (_mavSerial.available()) {
    uint8_t c = _mavSerial.read();
    if (mavlink_parse_char(MAVLINK_COMM_0, c, &msg, &status)) {
      handleMessage(msg);
    }
  }
}

void MavlinkTelemetry::handleMessage(const mavlink_message_t& msg) {
  String out;

  switch (msg.msgid) {
    case MAVLINK_MSG_ID_ATTITUDE:
      {
        mavlink_attitude_t att;
        mavlink_msg_attitude_decode(&msg, &att);
        float roll = att.roll * RAD_TO_DEG;
        float pitch = att.pitch * RAD_TO_DEG;
        float yaw = att.yaw * RAD_TO_DEG;

        out = "ATT," + String(roll, 1) + "," + String(pitch, 1) + "," + String(yaw, 1);
        Serial.println("[ATT] Roll: " + String(roll, 1) + " Pitch: " + String(pitch, 1) + " Yaw: " + String(yaw, 1));
        break;
      }

    case MAVLINK_MSG_ID_VFR_HUD:
      {
        mavlink_vfr_hud_t hud;
        mavlink_msg_vfr_hud_decode(&msg, &hud);
        out = "ALT," + String(hud.alt, 1);
        Serial.println("[ALT] Altitude: " + String(hud.alt, 1));
        break;
      }

    case MAVLINK_MSG_ID_SYS_STATUS:
      {
        mavlink_sys_status_t sys;
        mavlink_msg_sys_status_decode(&msg, &sys);
        float voltage = sys.voltage_battery / 1000.0;
        out = "BAT," + String(voltage, 2);
        Serial.println("[BAT] Voltage: " + String(voltage, 2) + "V");
        break;
      }

    default:
      // Uncomment this for verbose debugging of all message IDs
      // Serial.println("[DEBUG] Unhandled MAVLink msgid: " + String(msg.msgid));
      return;
  }

  // Send over UDP
  if (out.length()) {
    _udp.beginPacket(_targetIP, _targetPort);
    _udp.print(out);
    _udp.endPacket();
  }
}
