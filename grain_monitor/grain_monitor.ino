/*
 * Grain Storage Monitor - ESP32 WROOM-32
 * Libraries (Library Manager): DHT sensor library (Adafruit) + Adafruit Unified Sensor,
 *                              LiquidCrystal I2C (Frank de Brabander), ESP32Servo (Kevin Harrington)
 * Board: "ESP32 Dev Module"   Serial Monitor: 115200 baud, line ending = Newline
 */
#include "config.h"
#include "system_state.h"
#include "sensors.h"
#include "fan.h"
#include "buzzer.h"
#include "servo_ctrl.h"
#include "stirrer.h"
#include "lcd_display.h"
#include "control.h"
#include "commands.h"
#include "serial_cmd.h"
#include "net.h"
#include "webpage.h"

void setup() {
  Serial.begin(115200);
  delay(200);
  fanBegin();          // outputs OFF first
  buzzerBegin();
  servoBegin();        // must run before stirrerBegin (reserves PWM timers)
  stirrerBegin();
  lcdBegin();
  sensorsBegin();
  netBegin();
  webBegin();
  serialCmdBegin();
}

void loop() {
  sensorsUpdate();
  netUpdate();
  webUpdate();
  serialCmdUpdate();
  controlUpdate();
  buzzerUpdate();
  lcdUpdate();
}
