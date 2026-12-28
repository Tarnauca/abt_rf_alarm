#include <cassert>

#include <Arduino.h>
#include "../src/main.cpp"

unsigned long fakeMillis = 0;
FakeSerial Serial;

std::vector<uint8_t> frame(protocol::Type type, uint32_t sequenceNumber) {
  std::vector<uint8_t> bytes(protocol::FRAME_SIZE);
  protocol::encode({type, sequenceNumber}, bytes.data());
  return bytes;
}

int main() {
  setup();
  assert(Serial.output.str().find("Radio ready") != std::string::npos);

#if RF_TEST_ROLE_A
  fakeMillis = INTERVAL_MS;
  loop();
  assert(sent == 1 && awaitingReply && sequence == 1);
  assert(radio.outgoing.back() == frame(protocol::Type::Request, 1));

  radio.incoming.push_back(frame(protocol::Type::Reply, 2));
  loop();
  assert(unexpected == 1 && awaitingReply && received == 0);

  radio.incoming.push_back(frame(protocol::Type::Reply, 1));
  loop();
  assert(received == 1 && !awaitingReply);

  fakeMillis += INTERVAL_MS;
  loop();
  assert(sequence == 2 && awaitingReply);
  fakeMillis += REPLY_TIMEOUT_MS;
  radio.incoming.push_back(frame(protocol::Type::Reply, 2));
  loop();
  assert(received == 1 && unexpected == 2 && timeouts == 1 && !awaitingReply);

  fakeMillis += INTERVAL_MS;
  loop();
  assert(sequence == 3 && awaitingReply);
  radio.incoming.push_back(frame(protocol::Type::Reply, 3));
  loop();
  assert(received == 2 && !awaitingReply);
#else
  radio.incoming.push_back(frame(protocol::Type::Request, 42));
  loop();
  assert(received == 1 && replyPending && radio.outgoing.empty());
  fakeMillis += TURNAROUND_MS - 1;
  loop();
  assert(radio.outgoing.empty());
  ++fakeMillis;
  loop();
  assert(sent == 1 && !replyPending);
  assert(radio.outgoing.back() == frame(protocol::Type::Reply, 42));

  radio.incoming.push_back(frame(protocol::Type::Reply, 42));
  loop();
  assert(unexpected == 1 && !replyPending);

  radio.incoming.push_back({0});
  loop();
  assert(invalid == 1);

  radio.incoming.push_back(frame(protocol::Type::Request, 43));
  loop();
  radio.sendSucceeds = false;
  fakeMillis += TURNAROUND_MS;
  loop();
  assert(!replyPending && sent == 1);
  assert(Serial.output.str().find("ERROR: radio could not start") !=
         std::string::npos);
#endif
}
