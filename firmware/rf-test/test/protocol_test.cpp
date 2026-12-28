#include <cassert>
#include <cstdint>

#include "../src/protocol.h"

int main() {
  using namespace protocol;
  uint8_t buffer[FRAME_SIZE];
  Frame decoded{Type::Request, 0};
  const uint32_t values[] = {0, 1, 0x12345678, UINT32_MAX};
  const Type types[] = {Type::Request, Type::Reply};

  for (Type type : types) {
    for (uint32_t value : values) {
      encode({type, value}, buffer);
      assert(decode(buffer, sizeof(buffer), decoded));
      assert(decoded.type == type);
      assert(decoded.sequence == value);
    }
  }

  encode({Type::Request, 0x12345678}, buffer);
  assert(buffer[2] == 0x12 && buffer[3] == 0x34 &&
         buffer[4] == 0x56 && buffer[5] == 0x78);
  assert(!decode(buffer, FRAME_SIZE - 1, decoded));
  assert(!decode(buffer, FRAME_SIZE + 1, decoded));
  buffer[0] = 0;
  assert(!decode(buffer, FRAME_SIZE, decoded));
  buffer[0] = MAGIC;
  buffer[1] = 3;
  assert(!decode(buffer, FRAME_SIZE, decoded));
}
