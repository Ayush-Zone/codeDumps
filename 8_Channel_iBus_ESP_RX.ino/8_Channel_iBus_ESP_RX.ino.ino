#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

// WiFi Configuration
const char* ssid = "ESP8266-UDP";
const char* password = "12345678";
WiFiUDP udp;
unsigned int localPort = 8888;
char incomingPacket[255];

// iBUS Configuration
#define IBUS_LENGTH 0x20
#define IBUS_COMMAND 0x40
uint8_t ibusBuffer[32];
unsigned long lastPacketTime = 0;
bool signalLost = true;

// Channel data storage (initialized to neutral position)
uint16_t channels[8] = { 1000, 1500, 1500, 1500, 1000, 1000, 1000, 1000 };

void setup() {
  Serial.begin(115200);

  // Start Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP: ");
  Serial.println(IP);

  // Start UDP
  udp.begin(localPort);
  Serial.printf("Listening on UDP port %d\n", localPort);
  Serial.println("Waiting for data in format: 100,150,200,100,150,100,50,75");
}

uint16_t calculateCRC(uint8_t* buffer, uint8_t length) {
  uint16_t crc = 0xFFFF;
  for (uint8_t i = 0; i < length; i++) {
    crc -= buffer[i];
  }
  return crc;
}

void sendIBUS() {
  if (signalLost) {
    static const uint16_t failsafe[8] = { 1000, 1500, 1500, 1500, 1000, 1000, 1000, 1000 };
    for (uint8_t i = 0; i < 8; i++) channels[i] = failsafe[i];
  }

  // Prepare iBUS packet
  ibusBuffer[0] = IBUS_LENGTH;
  ibusBuffer[1] = IBUS_COMMAND;

  // Insert channel data (little endian)
  for (int i = 0; i < 8; i++) {
    ibusBuffer[2 + (i * 2)] = channels[i] & 0xFF;
    ibusBuffer[3 + (i * 2)] = (channels[i] >> 8) & 0xFF;
  }

  // Fill remaining channels (9-14) with neutral position (0x05DC = 1500)
  for (int i = 8; i < 14; i++) {
    ibusBuffer[2 + (i * 2)] = 0xDC;
    ibusBuffer[3 + (i * 2)] = 0x05;
  }

  // Calculate and append checksum
  uint16_t crc = calculateCRC(ibusBuffer, 30);
  ibusBuffer[30] = crc & 0xFF;
  ibusBuffer[31] = (crc >> 8) & 0xFF;

  // Send packet
  Serial.write(ibusBuffer, 32);
}

void processUDP() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(incomingPacket, sizeof(incomingPacket) - 1);
    if (len > 0) {
      incomingPacket[len] = '\0';

      // Parse CSV and map 0-200 to 1000-2000
      int index = 0;
      char* token = strtok(incomingPacket, ",");

      while (token != NULL && index < 8) {
        int rawValue = atoi(token);
        // Map 0-200 to 1000-2000 with boundary checks
        channels[index] = constrain(map(rawValue, 0, 200, 1000, 2000), 1000, 2000);
        token = strtok(NULL, ",");
        index++;
      }

      // Validate we got 8 channels
      if (index == 8) {
        lastPacketTime = millis();
        signalLost = false;

        // Debug output
        Serial.print("Mapped Channels: ");
        for (int i = 0; i < 8; i++) {
          Serial.print(channels[i]);
          if (i < 7) Serial.print(", ");
        }
        Serial.println();
      } else {
        signalLost = true;
        Serial.println("Error: Expected 8 values");
      }
    }
  }
}

void loop() {
  processUDP();

  // Check for signal loss (1 second timeout)
  if (millis() - lastPacketTime > 1000) {
    if (!signalLost) {
      Serial.println("Signal lost - entering failsafe");
    }
    signalLost = true;
  }

  sendIBUS();
  delay(7);  // Maintain ~7ms update rate
}