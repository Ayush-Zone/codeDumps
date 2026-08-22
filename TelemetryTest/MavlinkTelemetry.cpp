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
  String out;  // Buffer to hold the outgoing telemetry string

  switch (msg.msgid) {

    // ────────────────────────────────
    // Attitude Data: Roll, Pitch, Yaw
    // ────────────────────────────────
    case MAVLINK_MSG_ID_ATTITUDE: {
      mavlink_attitude_t att;
      mavlink_msg_attitude_decode(&msg, &att);

      // Convert from radians to degrees
      float roll = att.roll * RAD_TO_DEG;
      float pitch = att.pitch * RAD_TO_DEG;
      float yaw = att.yaw * RAD_TO_DEG;

      out = "ATT," + String(roll, 1) + "," + String(pitch, 1) + "," + String(yaw, 1);

      Serial.println("[ATT] Roll: " + String(roll, 1) +
                     " Pitch: " + String(pitch, 1) +
                     " Yaw: " + String(yaw, 1));
      break;
    }

    // ─────────────────────────────────────────────────
    // VFR_HUD Data: Altitude, Groundspeed, Airspeed,
    // Heading, Climb Rate
    // ─────────────────────────────────────────────────
    case MAVLINK_MSG_ID_VFR_HUD: {
      mavlink_vfr_hud_t hud;
      mavlink_msg_vfr_hud_decode(&msg, &hud);

      float alt = hud.alt;
      float groundspeed = hud.groundspeed;
      float airspeed = hud.airspeed;
      float heading = hud.heading;  // in degrees
      float climb = hud.climb;

      out = "HUD," + String(alt, 1) + "," +
                   String(groundspeed, 1) + "," +
                   String(airspeed, 1) + "," +
                   String(heading, 0) + "," +
                   String(climb, 1);

      Serial.println("[HUD] Alt: " + String(alt, 1) +
                     " GS: " + String(groundspeed, 1) +
                     " AS: " + String(airspeed, 1) +
                     " HDG: " + String(heading, 0) +
                     " Climb: " + String(climb, 1));
      break;
    }

    // ────────────────────────────────
    // Battery Status: Voltage (Volts)
    // ────────────────────────────────
    case MAVLINK_MSG_ID_SYS_STATUS: {
      mavlink_sys_status_t sys;
      mavlink_msg_sys_status_decode(&msg, &sys);

      float voltage = sys.voltage_battery / 1000.0;  // mV to V

      out = "BAT," + String(voltage, 2);

      Serial.println("[BAT] Voltage: " + String(voltage, 2) + "V");
      break;
    }

    // ───────────────────────────────────────────────
    // GPS Data: Latitude, Longitude, Altitude, Sats
    // ───────────────────────────────────────────────
    case MAVLINK_MSG_ID_GPS_RAW_INT: {
      mavlink_gps_raw_int_t gps;
      mavlink_msg_gps_raw_int_decode(&msg, &gps);

      float lat = gps.lat / 1E7;        // Convert from int to float
      float lon = gps.lon / 1E7;
      float alt = gps.alt / 1000.0;     // mm to m
      uint8_t sats = gps.satellites_visible;

      out = "GPS," + String(lat, 6) + "," +
                   String(lon, 6) + "," +
                   String(alt, 1) + "," +
                   String(sats);

      Serial.println("[GPS] Lat: " + String(lat, 6) +
                     " Lon: " + String(lon, 6) +
                     " Alt: " + String(alt, 1) +
                     " Sats: " + String(sats));
      break;
    }

    // ────────────────────────────────
    // Ignore all other messages
    // ────────────────────────────────
    default:
      return;
  }

  // ────────────────────────────────────
  // Send the data over UDP if available
  // ────────────────────────────────────
  if (out.length()) {
    _udp.beginPacket(_targetIP, _targetPort);
    _udp.print(out);
    _udp.endPacket();
  }
}

