#include <Arduino.h>
#include <RH_ASK.h>
#include <SPI.h>
#include <stdio.h>

#ifndef RF_ONE_WAY_TX
#error "Define RF_ONE_WAY_TX as 1 for the transmitter or 0 for the receiver"
#endif
#if RF_ONE_WAY_TX != 0 && RF_ONE_WAY_TX != 1
#error "RF_ONE_WAY_TX must be 0 or 1"
#endif

namespace {

constexpr uint8_t RX_PIN = 4;
constexpr uint8_t TX_PIN = 5;
constexpr uint16_t RF_BIT_RATE = 2000;

RH_ASK radio(RF_BIT_RATE, RX_PIN, TX_PIN);

#if RF_ONE_WAY_TX
constexpr unsigned long INTERVAL_MS = 2000;
unsigned long lastSendAt = 0;
uint32_t sequence = 0;
#endif

}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.println(F("433 MHz one-way test"));
#if RF_ONE_WAY_TX
  Serial.println(F("Role: transmitter"));
#else
  Serial.println(F("Role: receiver"));
#endif
  if (!radio.init()) {
    Serial.println(F("ERROR: radio initialization failed; test halted"));
    while (true) {
      delay(1000);
    }
  }
  Serial.println(F("Radio ready"));
}

void loop() {
#if RF_ONE_WAY_TX
  unsigned long now = millis();
  if (now - lastSendAt >= INTERVAL_MS) {
    lastSendAt = now;
    ++sequence;
    char buffer[RH_ASK_MAX_MESSAGE_LEN];
    int messageLength = snprintf(buffer, sizeof(buffer),
                                 "Hello from Tx device #%lu",
                                 static_cast<unsigned long>(sequence));
    if (messageLength <= 0 || messageLength >= static_cast<int>(sizeof(buffer))) {
      Serial.println(F("ERROR: test message could not be formatted"));
      return;
    }
    if (radio.send(reinterpret_cast<const uint8_t*>(buffer),
                   static_cast<uint8_t>(messageLength))) {
      radio.waitPacketSent();
      Serial.print(F("TX: sent Hello from Tx device #"));
      Serial.println(sequence);
    } else {
      Serial.println(F("ERROR: radio could not start transmission"));
    }
  }
#else
  uint8_t buffer[RH_ASK_MAX_MESSAGE_LEN + 1];
  uint8_t length = RH_ASK_MAX_MESSAGE_LEN;
  if (radio.recv(buffer, &length)) {
    buffer[length] = '\0';
    Serial.print(F("RX: received "));
    Serial.println(reinterpret_cast<const char*>(buffer));
  }
#endif
}