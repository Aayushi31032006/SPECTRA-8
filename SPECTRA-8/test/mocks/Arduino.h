#ifndef ARDUINO_H
#define ARDUINO_H
#include <stdint.h>
#include <stddef.h>
uint32_t millis();
void delay(uint32_t ms);
#ifndef F
#define F(x) x
#endif
class MockSerial {
public:
  void begin(unsigned long) {}
  operator bool() const { return true; }
  template <typename T> void print(const T &) {}
  template <typename T, typename U> void print(const T &, const U &) {}
  template <typename T> void println(const T &) {}
  void println() {}
};
extern MockSerial Serial;
#endif
