#ifndef PS2_CONTROLLER_H
#define PS2_CONTROLLER_H

#include <Arduino.h>

class PS2Controller {
public:
  PS2Controller(uint8_t datPin, uint8_t cmdPin, uint8_t selPin, uint8_t clkPin);

  void begin();
  void read();
  uint16_t getButtons() const;
  uint8_t getLX() const;
  uint8_t getLY() const;
  uint8_t getRX() const;
  uint8_t getRY() const;
  bool isConnected() const;

private:
  uint8_t _dat, _cmd, _sel, _clk;
  uint8_t _data[9];
  bool _connected;

  uint8_t shift(uint8_t dataOut);
};

#endif
