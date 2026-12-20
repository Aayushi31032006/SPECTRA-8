#ifndef ADAFRUIT_ADS1X15_H
#define ADAFRUIT_ADS1X15_H
#include <stdint.h>
#include "Wire.h"
typedef enum { GAIN_TWOTHIRDS=0, GAIN_ONE=1, GAIN_TWO=2, GAIN_FOUR=3, GAIN_EIGHT=4, GAIN_SIXTEEN=5 } adsGain_t;
extern int16_t mockAdcValues[2][4];
class Adafruit_ADS1115 {
  uint8_t address_;
public:
  bool begin(uint8_t address=0x48, TwoWire *wire=&Wire) { (void)wire; address_=address; return true; }
  void setGain(adsGain_t) {}
  int16_t readADC_SingleEnded(uint8_t channel) { return mockAdcValues[address_==0x48?0:1][channel]; }
};
#endif
