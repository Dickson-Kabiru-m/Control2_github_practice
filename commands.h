#pragma once
#include <Arduino.h>
// Shared command handler used by both the serial monitor and the web page.
// Returns true on success; "reply" holds a human-readable message.
bool handleCommand(String name, String val, String &reply);
