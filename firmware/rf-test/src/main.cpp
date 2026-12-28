#include <Arduino.h>
#include <RH_ASK.h>
#include <SPI.h>

#include "protocol.h"

#ifndef RF_TEST_ROLE_A
#error "Define RF_TEST_ROLE_A as 1 for the initiator or 0 for the responder"
#endif
#if RF_TEST_ROLE_A != 0 && RF_TEST_ROLE_A != 1
#error "RF_TEST_ROLE_A must be 0 or 1"
#endif

namespace {

constexpr uint8_t RX_PIN = 4;
constexpr uint8_t TX_PIN = 5;
constexpr uint16_t RF_BIT_RATE = 2000;
constexpr unsigned long REPLY_TIMEOUT_MS = 1500;
constexpr unsigned long INTERVAL_MS = 2000;
constexpr unsigned long TURNAROUND_MS = 40;
constexpr unsigned long SUMMARY_INTERVAL_MS = 10000;

RH_ASK radio(RF_BIT_RATE, RX_PIN, TX_PIN);
uint32_t sent = 0;
uint32_t received = 0;
uint32_t timeouts = 0;
uint32_t invalid = 0;
uint32_t unexpected = 0;
unsigned long lastSummaryAt = 0;

#if RF_TEST_ROLE_A
uint32_t sequence = 0;
bool awaitingReply = false;
unsigned long requestSentAt = 0;
unsigned long lastExchangeAt = 0;
#else
bool replyPending = false;
uint32_t pendingSequence = 0;
unsigned long requestReceivedAt = 0;
#endif

bool elapsed(unsigned long now, unsigned long start, unsigned long duration) {
  return now - start >= duration;
}

bool sendFrame(protocol::Type type, uint32_t sequenceNumber) {
  uint8_t buffer[protocol::FRAME_SIZE];
  protocol::encode({type, sequenceNumber}, buffer);
  if (!radio.send(buffer, sizeof(buffer))) {
    Serial.println(F("ERROR: radio could not start transmission"));
    return false;
  }
  radio.waitPacketSent();
  ++sent;
  Serial.print(F("Sent "));
  Serial.print(type == protocol::Type::Request ? F("request #") : F("reply #"));
  Serial.println(sequenceNumber);
  return true;
}

void printSummary() {
  Serial.print(F("Summary: sent="));
  Serial.print(sent);
  Serial.print(F(" received="));
  Serial.print(received);
  Serial.print(F(" timeouts="));
  Serial.print(timeouts);
  Serial.print(F(" invalid="));
  Serial.print(invalid);
  Serial.print(F(" unexpected="));
  Serial.println(unexpected);
}

void processFrame(const protocol::Frame& frame) {
#if RF_TEST_ROLE_A
  if (frame.type != protocol::Type::Reply || !awaitingReply ||
      frame.sequence != sequence ||
      elapsed(millis(), requestSentAt, REPLY_TIMEOUT_MS)) {
    ++unexpected;
    Serial.println(F("Ignored unexpected or late frame"));
    return;
  }
  ++received;
  awaitingReply = false;
  lastExchangeAt = millis();
  Serial.print(F("Received reply #"));
  Serial.println(frame.sequence);
#else
  if (frame.type != protocol::Type::Request || replyPending) {
    ++unexpected;
    Serial.println(F("Ignored unexpected frame"));
    return;
  }
  ++received;
  pendingSequence = frame.sequence;
  requestReceivedAt = millis();
  replyPending = true;
  Serial.print(F("Received request #"));
  Serial.println(frame.sequence);
#endif
}

void receiveFrame() {
  uint8_t buffer[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t length = sizeof(buffer);
  if (!radio.recv(buffer, &length)) {
    return;
  }
  protocol::Frame frame;
  if (!protocol::decode(buffer, length, frame)) {
    ++invalid;
    Serial.println(F("Ignored invalid test frame"));
    return;
  }
  processFrame(frame);
}

}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.println(F("433 MHz half-duplex test"));
#if RF_TEST_ROLE_A
  Serial.println(F("Role A: initiator"));
#else
  Serial.println(F("Role B: responder"));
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
  receiveFrame();
  unsigned long now = millis();

#if RF_TEST_ROLE_A
  if (awaitingReply && elapsed(now, requestSentAt, REPLY_TIMEOUT_MS)) {
    ++timeouts;
    awaitingReply = false;
    lastExchangeAt = now;
    Serial.print(F("Timeout waiting for reply #"));
    Serial.println(sequence);
  }
  if (!awaitingReply && elapsed(now, lastExchangeAt, INTERVAL_MS)) {
    ++sequence;
    if (sendFrame(protocol::Type::Request, sequence)) {
      requestSentAt = millis();
      awaitingReply = true;
    } else {
      lastExchangeAt = millis();
    }
  }
#else
  if (replyPending && elapsed(now, requestReceivedAt, TURNAROUND_MS)) {
    sendFrame(protocol::Type::Reply, pendingSequence);
    replyPending = false;
  }
#endif

  now = millis();
  if (elapsed(now, lastSummaryAt, SUMMARY_INTERVAL_MS)) {
    printSummary();
    lastSummaryAt = now;
  }
}
