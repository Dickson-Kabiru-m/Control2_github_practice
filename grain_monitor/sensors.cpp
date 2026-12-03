#include "sensors.h"
#include <DHT.h>
#include "system_state.h"

static DHT dhtBin(PIN_DHT_BIN, DHT11);
static DHT dhtAmb(PIN_DHT_AMB, DHT22);
static uint8_t binFail = 0, ambFail = 0;
static uint32_t lastRead = 0;

static void readMoisture() {
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) { sum += analogRead(PIN_MOIST); delay(2); }
  int raw = sum / 16;
  g.moistRaw = raw;
  float span = (float)(cfg.moistDry - cfg.moistWet);
  float pct = span != 0 ? (cfg.moistDry - raw) * 100.0f / span : 0;
  g.moisture = constrain(pct, 0.0f, 100.0f);
}

static void readDht() {
  float t = dhtBin.readTemperature(), h = dhtBin.readHumidity();
  if (!isnan(t) && !isnan(h)) { g.binTemp = t; g.binHum = h; g.binOk = true; binFail = 0; }
  else if (++binFail >= 3) g.binOk = false;

  t = dhtAmb.readTemperature(); h = dhtAmb.readHumidity();
  if (!isnan(t) && !isnan(h)) { g.ambTemp = t; g.ambHum = h; g.ambOk = true; ambFail = 0; }
  else if (++ambFail >= 3) g.ambOk = false;
}

void sensorsBegin() {
  dhtBin.begin();
  dhtAmb.begin();
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_MOIST, ADC_11db);
  pinMode(PIN_MOIST, INPUT);
  readMoisture();
}

void sensorsUpdate() {
  if (lastRead != 0 && millis() - lastRead < SENSOR_INTERVAL_MS) return;
  lastRead = millis();
  readDht();
  readMoisture();
}
