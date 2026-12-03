#include "servo_ctrl.h"
#include <ESP32Servo.h>
#include "system_state.h"

static Servo vent;
static int8_t lastState = -1;

void servoBegin() {
  ESP32PWM::allocateTimer(0);   // reserved for servo (50 Hz)
  ESP32PWM::allocateTimer(1);   // reserved for motor PWM (20 kHz)
  vent.setPeriodHertz(50);
  vent.attach(PIN_SERVO, 500, 2400);
  vent.write(cfg.servoClosedAngle);   // start at the given closed angle
  g.servoOpen = false;
  lastState = 0;
}

void servoWriteAngle(int angle) { vent.write(constrain(angle, 0, 180)); }

void servoSet(bool open) {
  if (lastState == (int8_t)open) return;
  lastState = open;
  g.servoOpen = open;
  vent.write(open ? cfg.servoOpenAngle : cfg.servoClosedAngle);
}
