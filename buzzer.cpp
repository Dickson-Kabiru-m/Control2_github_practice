#include "buzzer.h"
#include "relay.h"
static uint32_t offAt = 0;
static bool active = false;
void buzzerBegin() { relayBegin(PIN_RELAY_BUZZER); }
void buzzerClick() { relayWrite(PIN_RELAY_BUZZER, true); active = true; offAt = millis() + BUZZER_CLICK_MS; }
void buzzerUpdate() {
  if (active && (int32_t)(millis() - offAt) >= 0) { relayWrite(PIN_RELAY_BUZZER, false); active = false; }
}
