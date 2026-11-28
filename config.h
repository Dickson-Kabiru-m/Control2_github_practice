#pragma once
// =====================================================================
//  GRAIN STORAGE MONITOR - CONFIG  (ESP32 WROOM-32, 30-pin DevKit)
// =====================================================================

// ---------- WiFi ----------
#define WIFI_SSID        "YOUR_WIFI_NAME"
#define WIFI_PASS        "YOUR_WIFI_PASSWORD"
#define HOSTNAME         "grain-monitor"     // reachable as http://grain-monitor.local
#define WIFI_RETRY_MS    15000

// ---------- PINOUT ----------
// Sensors
#define PIN_DHT_BIN      4     // DHT11 #1 - inside grain bin (used for control)
#define PIN_DHT_AMB      16    // DHT11 #2 - outside / ambient air (monitor only)
#define PIN_MOIST        34    // Capacitive moisture sensor AOUT (ADC1, input only)
// I2C LCD 1602 (PCF8574 backpack)
#define PIN_LCD_SDA      21
#define PIN_LCD_SCL      22
#define LCD_ADDR         0x27  // try 0x3F if the screen stays blank
// TB6612FNG - stirrer motor (channel A)
#define PIN_MOTOR_PWM    25    // PWMA
#define PIN_MOTOR_IN1    26    // AIN1
#define PIN_MOTOR_IN2    27    // AIN2
#define PIN_MOTOR_STBY   33    // STBY
// Servo (vent flap)
#define PIN_SERVO        13
// Relays
#define PIN_RELAY_FAN    18
#define PIN_RELAY_BUZZER 19
#define RELAY_ACTIVE_LOW true  // most 5V relay modules are active-LOW

// ---------- SENSORS ----------
#define SENSOR_INTERVAL_MS 2000   // DHT11 needs >= 1 s between reads
// Moisture sensor raw ADC calibration (12-bit, 0..4095). Capacitive: DRY = high, WET = low.
// Tune with the serial commands "cal dry" / "cal wet", then paste the numbers here.
#define MOIST_RAW_DRY    3000
#define MOIST_RAW_WET    1300

// ---------- AERATION THRESHOLDS (dummy values - tune later) ----------
#define DEFAULT_TEMP_MIN   20.0f  // aerate when bin temp  BELOW this (C)
#define DEFAULT_HUM_MAX    70.0f  // aerate when bin humidity ABOVE this (%)
#define DEFAULT_MOIST_MAX  60.0f  // aerate when grain moisture ABOVE this (%)
// Hysteresis: values must recover by this much before turning OFF
#define TEMP_HYST          2.0f
#define HUM_HYST           5.0f
#define MOIST_HYST         3.0f
// Anti-chatter timers (increase for the real system)
#define MIN_ON_MS          10000UL
#define MIN_OFF_MS         5000UL

// ---------- ACTUATORS ----------
#define STIRRER_SPEED      200    // 0..255 PWM duty
#define SERVO_CLOSED_ANGLE 0      // start / closed position (tune me)
#define SERVO_OPEN_ANGLE   90     // open position (tune me)
#define BUZZER_CLICK_MS    80

// ---------- UI ----------
#define LCD_PAGE_MS        3000   // LCD alternates between 2 pages
#define SERIAL_STATUS_MS   10000  // periodic status print, 0 = disabled
