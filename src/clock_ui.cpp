#include "app_state.h"

// ==========================================
// CLOCK & DATE SLIDES (Adafruit GFX Fonts + Rolling Seconds)
// ==========================================

// Slide 1: TIME (Built-in Adafruit GFX fonts + rolling seconds animation)
void drawSlide1_Time(int xOffset, struct tm *t) {
  display.setTextWrap(false);
  display.setTextColor(SSD1306_WHITE);

  if (!timeSynced) {
    display.setFont(FONT_BOLD_24PT);
    display.setTextSize(1);
    int16_t x1, y1;
    uint16_t w1, h1;
    display.getTextBounds("--:--", 0, 0, &x1, &y1, &w1, &h1);
    int tx = xOffset + (128 - (int)w1) / 2 - x1;
    display.setCursor(tx, 38);
    display.print("--:--");

    display.setFont(NULL);
    const char *msg = "Sync via WiFi";
    int msgW = strlen(msg) * 6;
    display.setCursor(xOffset + (128 - msgW) / 2, 50);
    display.print(msg);
    display.setTextWrap(true);
    return;
  }

  /*
   * Fallback Option B (Dual-Color Yellow/Blue OLED Layout — use instead of Option A only if requested):
   * - FreeSansBold18pt7b at bigBaseY = 51, x = 2, 22, 52, 72
   * - Colon circles r = 2 at (47, 33) and (47, 45)
   * - AM/PM pill at (96, 20, 29, 12)
   * - Rolling seconds box at (96, 35, 29, 21) with FreeSansBold9pt7b and top clip mask fillRect(boxX, 12, boxW, boxY - 11, SSD1306_BLACK)
   */

  int h12 = t->tm_hour % 12;
  if (h12 == 0) h12 = 12;

  char hourBuf[4];
  char minBuf[4];
  snprintf(hourBuf, sizeof(hourBuf), "%02d", h12);
  snprintf(minBuf, sizeof(minBuf), "%02d", t->tm_min);
  const char *ampm = (t->tm_hour >= 12) ? "PM" : "AM";

  const char *shortDays[] = { "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT" };
  const char *shortMonths[] = { "JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC" };
  int wday = (t->tm_wday >= 0 && t->tm_wday <= 6) ? t->tm_wday : 0;
  int mon  = (t->tm_mon >= 0 && t->tm_mon <= 11) ? t->tm_mon : 0;

  // 1. Top-Left Date + AM/PM Pill + Divider Line
  char dateHeader[20];
  snprintf(dateHeader, sizeof(dateHeader), "%s %02d %s", shortDays[wday], t->tm_mday, shortMonths[mon]);
  display.setFont(NULL);
  display.setTextSize(1);
  display.setCursor(xOffset + 3, 5);
  display.print(dateHeader);

  display.fillRoundRect(xOffset + 68, 3, 22, 11, 2, SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
  display.setCursor(xOffset + 74, 5);
  display.print(ampm);
  display.setTextColor(SSD1306_WHITE);

  display.drawFastHLine(xOffset + 3, 17, 90, SSD1306_WHITE);

  // 2. Top-Right Rolling Seconds Window (drawn BEFORE Big HH:MM so lower clip mask doesn't clip minBuf[1])
  const int boxX = xOffset + 97;
  const int boxY = 0;
  const int boxW = 29;
  const int boxH = 18;
  const int secBaseY = boxY + 15;
  const unsigned long SEC_ROLL_MS = 300;

  static int lastSec = -1;
  static int prevSec = 0;
  static unsigned long secChangeMs = 0;

  if (t->tm_sec != lastSec) {
    prevSec = (lastSec == -1) ? t->tm_sec : lastSec;
    lastSec = t->tm_sec;
    secChangeMs = millis();
  }

  unsigned long rollElapsed = millis() - secChangeMs;
  bool isRolling = (rollElapsed < SEC_ROLL_MS);
  float p = isRolling ? ((float)rollElapsed / (float)SEC_ROLL_MS) : 1.0f;
  float inv = 1.0f - p;
  float ease = 1.0f - (inv * inv * inv); // Cubic ease-out
  int travel = (int)(ease * 18.0f + 0.5f);

  display.setFont(FONT_BOLD_9PT);
  display.setTextSize(1);

  char newTens = '0' + (t->tm_sec / 10);
  char oldTens = '0' + (prevSec / 10);
  if (isRolling && oldTens != newTens) {
    display.setCursor(boxX + 4, secBaseY + travel);
    display.print(oldTens);
    display.setCursor(boxX + 4, secBaseY - 18 + travel);
    display.print(newTens);
  } else {
    display.setCursor(boxX + 4, secBaseY);
    display.print(newTens);
  }

  char newOnes = '0' + (t->tm_sec % 10);
  char oldOnes = '0' + (prevSec % 10);
  if (isRolling && oldOnes != newOnes) {
    display.setCursor(boxX + 15, secBaseY + travel);
    display.print(oldOnes);
    display.setCursor(boxX + 15, secBaseY - 18 + travel);
    display.print(newOnes);
  } else {
    display.setCursor(boxX + 15, secBaseY);
    display.print(newOnes);
  }

  // Black clip masks immediately below box and on top border before drawing border
  display.fillRect(boxX, boxY + boxH - 1, boxW, 20, SSD1306_BLACK);
  display.fillRect(boxX, boxY, boxW, 2, SSD1306_BLACK);
  display.drawRoundRect(boxX, boxY, boxW, boxH, 3, SSD1306_WHITE);

  // 3. Option A (Ultra Big): HH : MM in FreeSansBold24pt7b
  const int bigBaseY = 58;
  display.setFont(FONT_BOLD_24PT);
  display.setTextSize(1);
  display.setCursor(xOffset + 3, bigBaseY);
  display.print(hourBuf[0]);
  display.setCursor(xOffset + 30, bigBaseY);
  display.print(hourBuf[1]);
  display.setCursor(xOffset + 70, bigBaseY);
  display.print(minBuf[0]);
  display.setCursor(xOffset + 97, bigBaseY);
  display.print(minBuf[1]);

  if ((millis() % 1000) < 500) {
    display.fillCircle(xOffset + 63, 35, 3, SSD1306_WHITE);
    display.fillCircle(xOffset + 63, 50, 3, SSD1306_WHITE);
  }

  display.setFont(NULL);
  display.setTextWrap(true);
}

// Slide 2: DATE (Built-in Adafruit GFX fonts, pill badge & pearl separator)
void drawSlide2_Date(int xOffset, struct tm *t) {
  display.setTextWrap(false);
  display.setTextColor(SSD1306_WHITE);

  if (!timeSynced) {
    const char *unsyncedLabel = "CLOCK UNSYNCED";
    int badgeW = strlen(unsyncedLabel) * 6 + 14;
    int badgeX = xOffset + (128 - badgeW) / 2;
    display.fillRoundRect(badgeX, 2, badgeW, 12, 3, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(badgeX + 7, 4);
    display.print(unsyncedLabel);
    display.setTextColor(SSD1306_WHITE);

    const char *msg = "Connect to WiFi";
    int msgW = strlen(msg) * 6;
    display.setCursor(xOffset + (128 - msgW) / 2, 32);
    display.print(msg);

    display.drawFastHLine(xOffset + 10, 60, 48, SSD1306_WHITE);
    display.fillCircle(xOffset + 64, 60, 2, SSD1306_WHITE);
    display.drawFastHLine(xOffset + 70, 60, 48, SSD1306_WHITE);

    display.setFont(NULL);
    display.setTextWrap(true);
    return;
  }

  const char *fullMonths[] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
  };
  const char *fullDays[] = {
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
  };

  int mon  = (t->tm_mon >= 0 && t->tm_mon <= 11) ? t->tm_mon : 0;
  int wday = (t->tm_wday >= 0 && t->tm_wday <= 6) ? t->tm_wday : 0;
  int year = t->tm_year + 1900;

  // 1. Top: Day of Week in rounded pill badge
  const char *dayName = fullDays[wday];
  int dayLen = strlen(dayName);
  int badgeW = dayLen * 6 + 14;
  int badgeX = xOffset + (128 - badgeW) / 2;
  display.fillRoundRect(badgeX, 2, badgeW, 12, 3, SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(badgeX + 7, 4);
  display.print(dayName);
  display.setTextColor(SSD1306_WHITE);

  // 2. Middle Left: Big 2-digit Day of Month (FreeSansBold24pt7b)
  char dayBuf[4];
  snprintf(dayBuf, sizeof(dayBuf), "%02d", t->tm_mday);
  display.setFont(FONT_BOLD_24PT);
  display.setTextSize(1);
  display.setCursor(xOffset + 4, 52);
  display.print(dayBuf[0]);
  display.setCursor(xOffset + 31, 52);
  display.print(dayBuf[1]);

  // 3. Middle Right: Full Month Name (5x7) & Year (FreeSansBold9pt7b, 12px spacing)
  display.setFont(NULL);
  display.setTextSize(1);
  display.setCursor(xOffset + 66, 24);
  display.print(fullMonths[mon]);

  char yearBuf[6];
  snprintf(yearBuf, sizeof(yearBuf), "%04d", year);
  display.setFont(FONT_BOLD_9PT);
  for (int i = 0; i < 4; i++) {
    display.setCursor(xOffset + 66 + i * 12, 48);
    display.print(yearBuf[i]);
  }

  // 4. Bottom: Decorative separator with center pearl at y = 60
  display.drawFastHLine(xOffset + 10, 60, 48, SSD1306_WHITE);
  display.fillCircle(xOffset + 64, 60, 2, SSD1306_WHITE);
  display.drawFastHLine(xOffset + 70, 60, 48, SSD1306_WHITE);

  display.setFont(NULL);
  display.setTextWrap(true);
}

// Master function: Draw Clock with Smooth Slide Transition
void drawClockFaceSlides() {
  display.clearDisplay();

  time_t nowSec;
  time(&nowSec);
  struct tm *t = gmtime(&nowSec);

  // 8-second total carousel loop:
  // 0 - 3500ms: Slide 1 (Time) stationary
  // 3500 - 4000ms: Smooth horizontal slide from Slide 1 -> Slide 2
  // 4000 - 7500ms: Slide 2 (Date) stationary
  // 7500 - 8000ms: Smooth horizontal slide from Slide 2 -> Slide 1
  unsigned long cycle = millis() % 8000;

  if (cycle < 3500) {
    drawSlide1_Time(0, t);
  } else if (cycle < 4000) {
    float p = (cycle - 3500) / 500.0f;
    float ease = p * p * (3.0f - 2.0f * p);
    int shift = (int)(ease * 128.0f);
    drawSlide1_Time(-shift, t);
    drawSlide2_Date(128 - shift, t);
  } else if (cycle < 7500) {
    drawSlide2_Date(0, t);
  } else {
    float p = (cycle - 7500) / 500.0f;
    float ease = p * p * (3.0f - 2.0f * p);
    int shift = (int)(ease * 128.0f);
    drawSlide2_Date(-shift, t);
    drawSlide1_Time(128 - shift, t);
  }
}

void drawTimeFaceStandalone() {
  display.clearDisplay();
  time_t nowSec;
  time(&nowSec);
  struct tm *t = gmtime(&nowSec);
  drawSlide1_Time(0, t);
}

void drawDateFaceStandalone() {
  display.clearDisplay();
  time_t nowSec;
  time(&nowSec);
  struct tm *t = gmtime(&nowSec);
  drawSlide2_Date(0, t);
}
