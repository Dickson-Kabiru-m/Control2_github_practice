#pragma once
#include <Arduino.h>
#include "config.h"

// Live state shared by all modules
struct SystemState {
  float binTemp = 0, binHum = 0, ambTemp = 0, ambHum = 0, moisture = 0;
  int   moistRaw = 0;
  bool  binOk = false, ambOk = false;
  bool  sysOn = true;          // master switch
  bool  autoMode = true;       // AUTO or MANUAL
  bool  aerationActive = false;
  bool  fanOn = false, stirOn = false, servoOpen = false;
  bool  online = false;        // WiFi connected
};

// Tunable at runtime (serial / web). Defaults come from config.h
struct Settings {
  float tempMin  = DEFAULT_TEMP_MIN;
  float humMax   = DEFAULT_HUM_MAX;
  float moistMax = DEFAULT_MOIST_MAX;
  int   moistDry = MOIST_RAW_DRY;
  int   moistWet = MOIST_RAW_WET;
  int   servoOpenAngle   = SERVO_OPEN_ANGLE;
  int   servoClosedAngle = SERVO_CLOSED_ANGLE;
};

extern SystemState g;
extern Settings cfg;
