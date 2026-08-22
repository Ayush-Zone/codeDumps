#include "UdpReceiver.h"
#include <Arduino.h>

UdpReceiver::UdpReceiver(unsigned int port) : localPort(port) {
  memset(channels, 0, sizeof(channels));
}

void UdpReceiver::begin() {
  udp.begin(localPort);
  Serial.printf("UDP receiver started on port %d\n", localPort);
}

bool UdpReceiver::receive() {
  char packetBuffer[255];
  int packetSize = udp.parsePacket();

  if (packetSize) {
    int len = udp.read(packetBuffer, sizeof(packetBuffer) - 1);
    if (len > 0) {
      packetBuffer[len] = '\0';

      int index = 0;
      char* token = strtok(packetBuffer, ",");

      while (token != NULL && index < MAX_CHANNELS) {
        channels[index] = atoi(token);
        token = strtok(NULL, ",");
        index++;
      }

      return true;
    }
  }

  return false;
}

int UdpReceiver::getChannel(int index) const {
  if (index >= 0 && index < MAX_CHANNELS) {
    return channels[index];
  }
  return 0;
}
