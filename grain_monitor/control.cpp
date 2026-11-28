#include "control.h"
#include "system_state.h"
#include "fan.h"
#include "stirrer.h"
#include "servo_ctrl.h"
#include "buzzer.h"

void controlUpdate() {
  static uint32_t lastChange = 0;
  static bool pFan = false, pStir = false, pVent = false;
  uint32_t now = millis();

  if (!g.sysOn) {                                   // master OFF
    g.fanOn = g.stirOn = g.aerationActive = false;
  } else if (g.autoMode) {                          // AUTO
    bool need = (g.binOk && g.binTemp < cfg.tempMin) ||
                (g.binOk && g.binHum  > cfg.humMax)  ||
                (g.moisture > cfg.moistMax);
    bool clear = (!g.binOk || (g.binTemp > cfg.tempMin + TEMP_HYST &&
                               g.binHum  < cfg.humMax  - HUM_HYST)) &&
                 (g.moisture < cfg.moistMax - MOIST_HYST);

    if (!g.aerationActive && need && now - lastChange >= MIN_OFF_MS) {
      g.aerationActive = true;  lastChange = now;
      Serial.println("[AUTO] Aeration ON");
    } else if (g.aerationActive && clear && now - lastChange >= MIN_ON_MS) {
      g.aerationActive = false; lastChange = now;
      Serial.println("[AUTO] Aeration OFF");
    }
    g.fanOn = g.stirOn = g.aerationActive;
  } else {                                          // MANUAL: keep flags set by commands
    g.aerationActive = g.fanOn;
  }

  fanSet(g.fanOn);
  stirrerSet(g.stirOn);
  servoSet(g.fanOn);                                // vent opens whenever the fan runs

  if ((g.fanOn && !pFan) || (g.stirOn && !pStir) || (g.servoOpen && !pVent)) buzzerClick();
  pFan = g.fanOn; pStir = g.stirOn; pVent = g.servoOpen;
}
