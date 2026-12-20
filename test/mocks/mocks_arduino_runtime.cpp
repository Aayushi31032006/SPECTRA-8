#include "Arduino.h"
#include "Adafruit_ADS1X15.h"

TwoWire Wire;
MockSerial Serial;

int16_t mockAdcValues[4][4];
bool mockAdcBeginResults[4];
uint8_t mockAdcBeginCalls[4];
int16_t mockDelayedAdcValues[4][4];
bool mockChangeAdcValuesOnDelay;
uint32_t mockClockMs;

uint32_t millis() {
  return mockClockMs;
}

void delay(uint32_t ms) {
  mockClockMs += ms;
  if (!mockChangeAdcValuesOnDelay) return;

  for (uint8_t adc = 0; adc < 4; ++adc) {
    for (uint8_t channel = 0; channel < 4; ++channel) {
      mockAdcValues[adc][channel] = mockDelayedAdcValues[adc][channel];
    }
  }
  mockChangeAdcValuesOnDelay = false;
}
