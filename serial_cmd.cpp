#include "serial_cmd.h"
#include "commands.h"
#include "system_state.h"

static String line;

static void printHelp() {
  Serial.println(F("\n=== Grain Monitor commands (115200 baud, Newline) ==="));
  Serial.println(F("status              show readings and states"));
  Serial.println(F("sys on|off          master switch"));
  Serial.println(F("mode auto|manual    control mode"));
  Serial.println(F("fan on|off          (manual only)"));
  Serial.println(F("stir on|off         (manual only)"));
  Serial.println(F("servo <0-180>       move servo to angle (manual, for tuning)"));
  Serial.println(F("sopen <deg> / sclosed <deg>   set servo open/closed angles"));
  Serial.println(F("tmin <C> / hmax <%> / mmax <%> set thresholds"));
  Serial.println(F("cal dry|wet         save current moisture raw value as dry/wet point"));
  Serial.println(F("help                this list\n"));
}

static void printStatus() {
  Serial.println(F("---------------- STATUS ----------------"));
  Serial.printf("System: %s | Mode: %s | WiFi: %s\n", g.sysOn ? "ON" : "OFF",
                g.autoMode ? "AUTO" : "MANUAL", g.online ? "ONLINE" : "OFFLINE");
  Serial.printf("Bin    : %.1f C  %.0f %%RH  %s\n", g.binTemp, g.binHum, g.binOk ? "" : "(SENSOR ERROR)");
  Serial.printf("Ambient: %.1f C  %.0f %%RH  %s\n", g.ambTemp, g.ambHum, g.ambOk ? "" : "(SENSOR ERROR)");
  Serial.printf("Moisture: %.0f %% (raw %d, dry %d, wet %d)\n", g.moisture, g.moistRaw, cfg.moistDry, cfg.moistWet);
  Serial.printf("Fan: %s | Stirrer: %s | Vent: %s\n", g.fanOn ? "ON" : "OFF", g.stirOn ? "ON" : "OFF", g.servoOpen ? "OPEN" : "CLOSED");
  Serial.printf("Thresholds: Tmin %.1f | Hmax %.0f | Mmax %.0f | Servo %d..%d\n",
                cfg.tempMin, cfg.humMax, cfg.moistMax, cfg.servoClosedAngle, cfg.servoOpenAngle);
  Serial.println(F("----------------------------------------"));
}

static void process(String s) {
  s.trim();
  if (s.length() == 0) return;
  String lower = s; lower.toLowerCase();
  if (lower == "help" || lower == "?") { printHelp(); return; }
  if (lower == "status")               { printStatus(); return; }
  int sp = s.indexOf(' ');
  String name = sp < 0 ? s : s.substring(0, sp);
  String val  = sp < 0 ? "" : s.substring(sp + 1);
  String reply;
  bool ok = handleCommand(name, val, reply);
  Serial.println(String(ok ? "OK: " : "ERR: ") + reply);
}

void serialCmdBegin() { printHelp(); }

void serialCmdUpdate() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') { process(line); line = ""; }
    else if (line.length() < 64) line += c;
  }
#if SERIAL_STATUS_MS > 0
  static uint32_t last = 0;
  if (millis() - last >= SERIAL_STATUS_MS) { last = millis(); printStatus(); }
#endif
}
