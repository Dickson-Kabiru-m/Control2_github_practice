#pragma once
#include <Arduino.h>
#include "config.h"

inline void relayWrite(uint8_t pin, bool on) {
  digitalWrite(pin, (on ^ RELAY_ACTIVE_LOW) ? HIGH : LOW);
}
inline void relayBegin(uint8_t pin) {
  relayWrite(pin, false);      // set OFF level before enabling output (no boot glitch)
  pinMode(pin, OUTPUT);
  relayWrite(pin, false);
}
