#ifndef RF_TEST_PROTOCOL_H
#define RF_TEST_PROTOCOL_H

#include <stddef.h>
#include <stdint.h>

namespace protocol {

constexpr size_t FRAME_SIZE = 6;
constexpr uint8_t MAGIC = 0xa7;

enum class Type : uint8_t {
  Request = 1,
  Reply = 2,
};

struct Frame {
  Type type;
  uint32_t sequence;
};

inline void encode(const Frame& frame, uint8_t* output) {
  output[0] = MAGIC;
  output[1] = static_cast<uint8_t>(frame.type);
  output[2] = static_cast<uint8_t>(frame.sequence >> 24);
  output[3] = static_cast<uint8_t>(frame.sequence >> 16);
  output[4] = static_cast<uint8_t>(frame.sequence >> 8);
  output[5] = static_cast<uint8_t>(frame.sequence);
}

inline bool decode(const uint8_t* input, size_t length, Frame& frame) {
  if (length != FRAME_SIZE || input[0] != MAGIC ||
      (input[1] != static_cast<uint8_t>(Type::Request) &&
       input[1] != static_cast<uint8_t>(Type::Reply))) {
    return false;
  }

  frame.type = static_cast<Type>(input[1]);
  frame.sequence = (static_cast<uint32_t>(input[2]) << 24) |
                   (static_cast<uint32_t>(input[3]) << 16) |
                   (static_cast<uint32_t>(input[4]) << 8) |
                   static_cast<uint32_t>(input[5]);
  return true;
}

}  // namespace protocol

#endif
