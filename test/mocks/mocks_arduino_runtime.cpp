#include "Arduino.h"
MockSerial Serial;
static uint32_t fakeMillis=0;
uint32_t millis(){ return fakeMillis; }
void delay(uint32_t ms){ fakeMillis += ms; }
