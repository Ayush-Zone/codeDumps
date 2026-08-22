#ifndef UDP_RECEIVER_H
#define UDP_RECEIVER_H

#include <WiFiUdp.h>

class UdpReceiver {
public:
  static const int MAX_CHANNELS = 8;

  UdpReceiver(unsigned int port = 8888);

  void begin();
  bool receive();  // Returns true if a packet was received and parsed
  int getChannel(int index) const;

private:
  WiFiUDP udp;
  unsigned int localPort;
  int channels[MAX_CHANNELS];
};

#endif
