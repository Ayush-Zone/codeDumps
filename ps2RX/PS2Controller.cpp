#include "PS2Controller.h"

PS2Controller::PS2Controller(uint8_t datPin, uint8_t cmdPin, uint8_t selPin, uint8_t clkPin)
  : _dat(datPin), _cmd(cmdPin), _sel(selPin), _clk(clkPin), _connected(false) {}

void PS2Controller::begin() {
  pinMode(_cmd, OUTPUT);
  pinMode(_sel, OUTPUT);
  pinMode(_clk, OUTPUT);
  pinMode(_dat, INPUT);

  digitalWrite(_cmd, HIGH);
  digitalWrite(_sel, HIGH);
  digitalWrite(_clk, HIGH);
  delay(100);
}

uint8_t PS2Controller::shift(uint8_t dataOut) {
  uint8_t dataIn = 0;
  for (int i = 0; i < 8; i++) {
    digitalWrite(_cmd, (dataOut & (1 << i)) ? HIGH : LOW);
    digitalWrite(_clk, LOW);
    delayMicroseconds(15);

    if (digitalRead(_dat)) dataIn |= (1 << i);

    digitalWrite(_clk, HIGH);
    delayMicroseconds(15);
  }
  return dataIn;
}

void PS2Controller::read() {
  digitalWrite(_sel, LOW);
  delayMicroseconds(10);

  shift(0x01);               // Start
  _data[0] = shift(0x42);    // Command
  _data[1] = shift(0x00);    // Should return 0x5A

  for (int i = 2; i < 9; i++) {
    _data[i] = shift(0x00);
  }

  digitalWrite(_sel, HIGH);

  _connected = (_data[1] == 0x5A);
}

bool PS2Controller::isConnected() const {
  return _connected;
}

uint16_t PS2Controller::getButtons() const {
  return (_data[3] << 8) | _data[2];
}

uint8_t PS2Controller::getLX() const { return _data[4]; }
uint8_t PS2Controller::getLY() const { return _data[5]; }
uint8_t PS2Controller::getRX() const { return _data[6]; }
uint8_t PS2Controller::getRY() const { return _data[7]; }
