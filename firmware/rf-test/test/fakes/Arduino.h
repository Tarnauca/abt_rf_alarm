#ifndef TEST_ARDUINO_H
#define TEST_ARDUINO_H

#include <cstdint>
#include <sstream>

#define F(value) value

extern unsigned long fakeMillis;

inline unsigned long millis() { return fakeMillis; }
inline void delay(unsigned long duration) { fakeMillis += duration; }

struct FakeSerial {
  std::ostringstream output;
  void begin(unsigned long) {}
  template <typename T> void print(const T& value) { output << value; }
  template <typename T> void println(const T& value) { output << value << '\n'; }
};

extern FakeSerial Serial;

#endif
