#include <cassert>
#include <string>

#include <Arduino.h>
#include "../src/main.cpp"

unsigned long fakeMillis = 0;
FakeSerial Serial;

int main() {
  setup();
  assert(Serial.output.str().find("Radio ready") != std::string::npos);

#if RF_ONE_WAY_TX
  loop();
  assert(radio.outgoing.empty());
  fakeMillis = INTERVAL_MS;
  loop();
  assert(radio.outgoing.size() == 1);
  const std::string sentMessage(radio.outgoing[0].begin(), radio.outgoing[0].end());
  assert(sentMessage == "Hello from Tx device #1");
  assert(Serial.output.str().find("TX: sent Hello from Tx device #1") != std::string::npos);
  radio.sendSucceeds = false;
  fakeMillis += INTERVAL_MS;
  loop();
  assert(radio.outgoing.size() == 1);
  assert(Serial.output.str().find("ERROR: radio could not start") != std::string::npos);
#else
  const std::string message = "Hello from Tx device #42";
  radio.incoming.emplace_back(message.begin(), message.end());
  loop();
  assert(Serial.output.str().find("RX: received Hello from Tx device #42") != std::string::npos);
  assert(radio.outgoing.empty());
#endif
}