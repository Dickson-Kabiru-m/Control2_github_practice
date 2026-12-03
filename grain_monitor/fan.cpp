#include "fan.h"
#include "relay.h"
void fanBegin()        { relayBegin(PIN_RELAY_FAN); }
void fanSet(bool on)   { relayWrite(PIN_RELAY_FAN, on); }
