#ifndef TEST_RH_ASK_H
#define TEST_RH_ASK_H

#include <algorithm>
#include <cstdint>
#include <deque>
#include <vector>

#define RH_ASK_MAX_MESSAGE_LEN 60

struct RH_ASK {
  std::deque<std::vector<uint8_t>> incoming;
  std::vector<std::vector<uint8_t>> outgoing;
  bool sendSucceeds = true;

  RH_ASK(uint16_t, uint8_t, uint8_t) {}
  bool init() { return true; }
  bool recv(uint8_t* buffer, uint8_t* length) {
    if (incoming.empty()) {
      return false;
    }
    const std::vector<uint8_t>& frame = incoming.front();
    *length = static_cast<uint8_t>(std::min<size_t>(*length, frame.size()));
    std::copy_n(frame.begin(), *length, buffer);
    incoming.pop_front();
    return true;
  }
  bool send(const uint8_t* buffer, uint8_t length) {
    if (!sendSucceeds) {
      return false;
    }
    outgoing.emplace_back(buffer, buffer + length);
    return true;
  }
  void waitPacketSent() {}
};

#endif
