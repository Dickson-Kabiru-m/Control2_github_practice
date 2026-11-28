#include "net.h"
#include <WiFi.h>
#include <ESPmDNS.h>
#include "system_state.h"

void netBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
}

void netUpdate() {
  static bool was = false;
  static uint32_t lastTry = 0;
  bool now = (WiFi.status() == WL_CONNECTED);
  g.online = now;

  if (now && !was) {
    Serial.printf("[NET] Online - open http://%s  (or http://%s.local)\n", WiFi.localIP().toString().c_str(), HOSTNAME);
    if (MDNS.begin(HOSTNAME)) MDNS.addService("http", "tcp", 80);
  }
  if (!now && was) Serial.println("[NET] WiFi lost - running offline (serial + auto still work)");

  if (!now && millis() - lastTry > WIFI_RETRY_MS) {
    lastTry = millis();
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }
  was = now;
}
