#include "stirrer.h"
#include <ESP32Servo.h>      // provides ESP32PWM (same LEDC allocator as the servo)
#include "system_state.h"

static ESP32PWM motorPwm;
static int8_t lastState = -1;

void stirrerBegin() {
  pinMode(PIN_MOTOR_IN1, OUTPUT);
  pinMode(PIN_MOTOR_IN2, OUTPUT);
  pinMode(PIN_MOTOR_STBY, OUTPUT);
  motorPwm.attachPin(PIN_MOTOR_PWM, 20000, 8);   // 20 kHz, 8-bit (silent)
  stirrerSet(false);
}

void stirrerSet(bool on) {
  if (lastState == (int8_t)on) return;
  lastState = on;
  if (on) {
    digitalWrite(PIN_MOTOR_STBY, HIGH);
    digitalWrite(PIN_MOTOR_IN1, HIGH);
    digitalWrite(PIN_MOTOR_IN2, LOW);
    motorPwm.write(STIRRER_SPEED);
  } else {
    motorPwm.write(0);
    digitalWrite(PIN_MOTOR_IN1, LOW);
    digitalWrite(PIN_MOTOR_IN2, LOW);
    digitalWrite(PIN_MOTOR_STBY, LOW);
  }
}
