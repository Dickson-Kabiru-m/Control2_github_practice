#include "commands.h"
#include "system_state.h"
#include "servo_ctrl.h"

bool handleCommand(String name, String val, String &reply) {
  name.trim(); name.toLowerCase();
  val.trim();  val.toLowerCase();
  bool on  = (val == "on"  || val == "1" || val == "true");
  bool off = (val == "off" || val == "0" || val == "false");

  if (name == "sys") {
    if (!on && !off) { reply = "Use: sys on|off"; return false; }
    g.sysOn = on;
    reply = on ? "System ON" : "System OFF - all outputs off";
    return true;
  }
  if (name == "mode") {
    if (val == "auto")        { g.autoMode = true;  reply = "AUTO mode"; return true; }
    if (val == "manual")      { g.autoMode = false; reply = "MANUAL mode"; return true; }
    reply = "Use: mode auto|manual"; return false;
  }
  if (name == "fan" || name == "stir") {
    if (!g.sysOn)    { reply = "System is OFF"; return false; }
    if (g.autoMode)  { reply = "Switch to MANUAL first"; return false; }
    if (!on && !off) { reply = "Use: " + name + " on|off"; return false; }
    if (name == "fan") g.fanOn = on; else g.stirOn = on;
    reply = name + (on ? " ON" : " OFF");
    return true;
  }
  if (name == "servo") {                    // raw angle for tuning, manual mode only
    if (!g.sysOn)   { reply = "System is OFF"; return false; }
    if (g.autoMode) { reply = "Switch to MANUAL first"; return false; }
    int a = val.toInt();
    if (val.length() == 0 || a < 0 || a > 180) { reply = "Use: servo 0..180"; return false; }
    servoWriteAngle(a);
    reply = "Servo moved to " + String(a);
    return true;
  }
  if (name == "tmin" || name == "hmax" || name == "mmax") {
    if (val.length() == 0) { reply = "Missing value"; return false; }
    float v = val.toFloat();
    if (name == "tmin") cfg.tempMin = v;
    else if (name == "hmax") cfg.humMax = v;
    else cfg.moistMax = v;
    reply = name + " = " + String(v, 1);
    return true;
  }
  if (name == "sopen" || name == "sclosed") {
    int a = val.toInt();
    if (val.length() == 0 || a < 0 || a > 180) { reply = "Use: " + name + " 0..180"; return false; }
    if (name == "sopen") cfg.servoOpenAngle = a; else cfg.servoClosedAngle = a;
    servoWriteAngle(g.servoOpen ? cfg.servoOpenAngle : cfg.servoClosedAngle);
    reply = name + " = " + String(a);
    return true;
  }
  if (name == "cal") {                       // moisture calibration: put sensor in dry air / water first
    if (val == "dry")      { cfg.moistDry = g.moistRaw; reply = "Dry raw = " + String(g.moistRaw); return true; }
    if (val == "wet")      { cfg.moistWet = g.moistRaw; reply = "Wet raw = " + String(g.moistRaw); return true; }
    reply = "Use: cal dry|wet"; return false;
  }
  reply = "Unknown command (type help)";
  return false;
}
