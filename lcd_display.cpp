#include "lcd_display.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "system_state.h"

static LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

static void printLine(uint8_t row, const char* s) {
  char b[17];
  snprintf(b, sizeof(b), "%-16s", s);
  lcd.setCursor(0, row);
  lcd.print(b);
}

void lcdBegin() {
  Wire.begin(PIN_LCD_SDA, PIN_LCD_SCL);
  lcd.init();
  lcd.backlight();
  printLine(0, "Grain Monitor");
  printLine(1, "Starting...");
  delay(1500);
}

void lcdUpdate() {
  static uint32_t lastDraw = 0, lastPage = 0;
  static uint8_t page = 0;
  uint32_t now = millis();
  if (now - lastDraw < 500) return;
  lastDraw = now;
  if (now - lastPage >= LCD_PAGE_MS) { lastPage = now; page ^= 1; }

  char l1[24], l2[24];
  if (page == 0) {                       // page 1: readings
    char t[8], h[8];
    if (g.binOk) { snprintf(t, sizeof t, "%.1f", g.binTemp); snprintf(h, sizeof h, "%.0f", g.binHum); }
    else         { strcpy(t, "--"); strcpy(h, "--"); }
    snprintf(l1, sizeof l1, "T:%sC H:%s%%", t, h);
    snprintf(l2, sizeof l2, "Moist:%.0f%% %s", g.moisture, !g.sysOn ? "OFF" : (g.autoMode ? "AUTO" : "MAN"));
  } else {                               // page 2: outputs + link
    snprintf(l1, sizeof l1, "Fan:%-3s Stir:%-3s", g.fanOn ? "ON" : "OFF", g.stirOn ? "ON" : "OFF");
    snprintf(l2, sizeof l2, "%-8s SYS:%-3s", g.online ? "ONLINE" : "OFFLINE", g.sysOn ? "ON" : "OFF");
  }
  printLine(0, l1);
  printLine(1, l2);
}
