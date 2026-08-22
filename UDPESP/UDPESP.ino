#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "ESP8266-UDP";
const char* password = "12345678";

WiFiUDP udp;
unsigned int localPort = 8888;
char incomingPacket[255];  // Buffer for incoming data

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
}

void loop() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    // Read packet into buffer
    int len = udp.read(incomingPacket, sizeof(incomingPacket) - 1);
    if (len > 0) {
      incomingPacket[len] = '\0';  // Null-terminate
      Serial.print("Raw: ");
      Serial.println(incomingPacket);

      // Parse CSV into integers
      int channels[8] = {0};
      int index = 0;
      char* token = strtok(incomingPacket, ",");
      
      while (token != NULL && index < 8) {
        channels[index] = atoi(token);  // Convert to integer
        token = strtok(NULL, ",");
        index++;
      }

      // Print parsed values
      Serial.print("Channels: ");
      for (int i = 0; i < 8; i++) {
        Serial.print(channels[i]);
        if (i < 7) Serial.print(", ");
      }
      Serial.println();

      // Use channels[] for motor/servo control
      // Example: analogWrite(D5, map(channels[0], 1000, 2000, 0, 255));
    }
  }
  delay(50);
}