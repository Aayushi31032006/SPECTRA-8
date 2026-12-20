#ifndef ADAFRUIT_ADS1X15_H
#define ADAFRUIT_ADS1X15_H
#include <stdint.h>
#include "Wire.h"
typedef enum { GAIN_TWOTHIRDS=0, GAIN_ONE=1, GAIN_TWO=2, GAIN_FOUR=3, GAIN_EIGHT=4, GAIN_SIXTEEN=5 } adsGain_t;
extern int16_t mockAdcValues[4][4];
extern bool mockAdcBeginResults[4];
extern uint8_t mockAdcBeginCalls[4];
class Adafruit_ADS1115 {
  uint8_t addressIndex_;
public:
  bool begin(uint8_t address=0x48, TwoWire *wire=&Wire) {
    (void)wire;
    if (address < 0x48 || address > 0x4B) return false;
    addressIndex_ = address - 0x48;
    ++mockAdcBeginCalls[addressIndex_];
    return mockAdcBeginResults[addressIndex_];
  }
  void setGain(adsGain_t) {}
  int16_t readADC_SingleEnded(uint8_t channel) {
    return channel < 4 ? mockAdcValues[addressIndex_][channel] : -1;
  }
};
#endif
