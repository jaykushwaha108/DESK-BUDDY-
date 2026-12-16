#include "app_state.h"

// ==========================================
// OLED FACE DRAWING HELPERS & 12 EMOJI EXPRESSIONS + STATS / BIRTHDAY / TORCH
// ==========================================

void drawHeart(int cx, int cy, int size) {
  int r = size / 2;
  display.fillCircle(cx - r / 2, cy - r / 3, r / 2, SSD1306_WHITE);
  display.fillCircle(cx + r / 2, cy - r / 3, r / 2, SSD1306_WHITE);
  display.fillTriangle(cx - r, cy - r / 6, cx + r, cy - r / 6, cx,
                       cy + size / 2, SSD1306_WHITE);
}

// 1. Idle Face (Alive pet: breathing bob, gaze tracking, smooth natural blinking, blushing cheeks, smile)
void drawIdleFace(int frame) {
  display.clearDisplay();

  int cycle = frame % 100;
  int bob = ((cycle % 30) < 15) ? 0 : 1;

  int lookX = 0;
  if (cycle >= 50 && cycle < 75) {
    lookX = 6;
  } else if (cycle >= 15 && cycle < 35) {
    lookX = -6;
  }

  bool isBlinking = (cycle >= 42 && cycle <= 46) || (cycle >= 88 && cycle <= 90);

  display.fillRoundRect(22, 10 + bob - (lookX < 0 ? 1 : 0), 32, 4, 2, SSD1306_WHITE);
  display.fillRoundRect(74, 10 + bob - (lookX > 0 ? 1 : 0), 32, 4, 2, SSD1306_WHITE);

  if (isBlinking) {
    display.fillRoundRect(20, 29 + bob, 36, 6, 3, SSD1306_WHITE);
    display.fillRoundRect(72, 29 + bob, 36, 6, 3, SSD1306_WHITE);
  } else {
    display.fillRoundRect(20, 16 + bob, 36, 32, 10, SSD1306_WHITE);
    display.fillRoundRect(72, 16 + bob, 36, 32, 10, SSD1306_WHITE);

    display.fillCircle(38 + lookX, 32 + bob, 7, SSD1306_BLACK);
    display.fillCircle(90 + lookX, 32 + bob, 7, SSD1306_BLACK);

    display.fillCircle(35 + lookX, 28 + bob, 2, SSD1306_WHITE);
    display.fillCircle(87 + lookX, 28 + bob, 2, SSD1306_WHITE);
    display.drawPixel(41 + lookX, 35 + bob, SSD1306_WHITE);
    display.drawPixel(93 + lookX, 35 + bob, SSD1306_WHITE);
  }

  display.fillCircle(14, 44 + bob, 3, SSD1306_WHITE);
  display.fillCircle(114, 44 + bob, 3, SSD1306_WHITE);

  display.drawCircle(64, 47 + bob, 7, SSD1306_WHITE);
  display.fillRect(54, 40 + bob, 20, 9, SSD1306_BLACK);
}

// 2. Happy Face (Joyful bounce, smiling arch eyes, pulsing blush, open laugh with tongue & sparkles)
void drawHappyFace(int frame) {
  display.clearDisplay();

  int bounce = (frame % 8 < 4) ? 0 : 2;

  display.fillRoundRect(22, 8 + bounce, 32, 3, 1, SSD1306_WHITE);
  display.fillRoundRect(74, 8 + bounce, 32, 3, 1, SSD1306_WHITE);

  for (int t = 0; t < 3; t++) {
    display.drawCircle(38, 36 + bounce, 16 + t, SSD1306_WHITE);
    display.drawCircle(90, 36 + bounce, 16 + t, SSD1306_WHITE);
  }
  display.fillRect(16, 36 + bounce, 96, 24, SSD1306_BLACK);

  int bR = (frame % 6 < 3) ? 4 : 5;
  display.fillCircle(18, 42 + bounce, bR, SSD1306_WHITE);
  display.fillCircle(110, 42 + bounce, bR, SSD1306_WHITE);

  display.fillRoundRect(50, 43 + bounce, 28, 15, 7, SSD1306_WHITE);
  display.fillRoundRect(52, 45 + bounce, 24, 11, 5, SSD1306_BLACK);
  display.fillCircle(64, 53 + bounce, 5, SSD1306_WHITE);

  if ((frame % 6) < 4) {
    int sx1 = 12, sy1 = 18 + bounce;
    display.drawLine(sx1 - 3, sy1, sx1 + 3, sy1, SSD1306_WHITE);
    display.drawLine(sx1, sy1 - 3, sx1, sy1 + 3, SSD1306_WHITE);

    int sx2 = 116, sy2 = 18 + bounce;
    display.drawLine(sx2 - 3, sy2, sx2 + 3, sy2, SSD1306_WHITE);
    display.drawLine(sx2, sy2 - 3, sx2, sy2 + 3, SSD1306_WHITE);
  }
}

// 3. Love Face (Heart eyes with real heartbeat pulse, floating hearts, shy blush & sweet smile)
void drawLoveFace(int frame) {
  display.clearDisplay();

  int pulse = (frame % 10 < 3) ? 28 : ((frame % 10 < 6) ? 24 : 26);

  drawHeart(38, 26, pulse);
  drawHeart(90, 26, pulse);

  int fY1 = 52 - ((frame * 2) % 56);
  int fX1 = 12 + (int)(sinf(frame * 0.25f) * 4.0f);
  if (fY1 >= 0 && fY1 < 56) drawHeart(fX1, fY1, 8);

  int fY2 = 52 - (((frame + 14) * 2) % 56);
  int fX2 = 116 + (int)(sinf((frame + 14) * 0.25f) * 4.0f);
  if (fY2 >= 0 && fY2 < 56) drawHeart(fX2, fY2, 8);

  display.drawLine(16, 42, 22, 38, SSD1306_WHITE);
  display.drawLine(20, 44, 26, 40, SSD1306_WHITE);
  display.drawLine(106, 38, 112, 42, SSD1306_WHITE);
  display.drawLine(102, 40, 108, 44, SSD1306_WHITE);

  display.fillRoundRect(52, 45, 24, 13, 6, SSD1306_WHITE);
  display.fillCircle(64, 53, 5, SSD1306_BLACK);
}

// 4. Playful Wink (Left winking with fluttery lashes, right sparkling eye with rotating twinkle, smirk & tongue)
void drawWinkFace(int frame) {
  display.clearDisplay();

  for (int t = 0; t < 3; t++) {
    display.drawCircle(38, 29, 14 + t, SSD1306_WHITE);
  }
  display.fillRect(18, 14, 40, 16, SSD1306_BLACK);
  display.drawLine(23, 31, 18, 27, SSD1306_WHITE);
  display.drawLine(21, 35, 16, 34, SSD1306_WHITE);
  display.drawLine(23, 39, 19, 42, SSD1306_WHITE);

  display.fillRoundRect(22, 14, 32, 3, 1, SSD1306_WHITE);

  display.fillRoundRect(72, 16, 36, 32, 10, SSD1306_WHITE);
  display.fillCircle(90, 32, 7, SSD1306_BLACK);

  int starRot = frame % 4;
  if (starRot < 2) {
    display.drawLine(86, 32, 94, 32, SSD1306_WHITE);
    display.drawLine(90, 28, 90, 36, SSD1306_WHITE);
  } else {
    display.drawLine(87, 29, 93, 35, SSD1306_WHITE);
    display.drawLine(87, 35, 93, 29, SSD1306_WHITE);
  }
  display.drawPixel(90, 32, SSD1306_WHITE);

  display.fillRoundRect(74, 10, 32, 3, 1, SSD1306_WHITE);

  drawHeart(22, 46, 8);
  display.fillCircle(112, 42, 3, SSD1306_WHITE);

  display.drawCircle(58, 44, 12, SSD1306_WHITE);
  display.fillRect(44, 34, 28, 12, SSD1306_BLACK);
  display.fillRoundRect(66, 47, 8, 8, 3, SSD1306_WHITE);
  display.drawLine(70, 47, 70, 52, SSD1306_BLACK);
}

// 5. Cool Face (Dark aviator sunglasses with dynamic sweeping gleam, raised brow, smug smirk & smoke puff)
void drawCoolFace(int frame) {
  display.clearDisplay();

  display.fillRoundRect(18, 16, 40, 26, 6, SSD1306_WHITE);
  display.fillRoundRect(70, 16, 40, 26, 6, SSD1306_WHITE);
  display.fillRoundRect(56, 22, 16, 6, 2, SSD1306_WHITE);
  display.drawLine(18, 20, 6, 24, SSD1306_WHITE);
  display.drawLine(110, 20, 122, 24, SSD1306_WHITE);

  int gleam = (frame * 3) % 55;
  if (gleam < 34) {
    display.drawLine(20 + gleam, 40, 26 + gleam, 18, SSD1306_BLACK);
    display.drawLine(21 + gleam, 40, 27 + gleam, 18, SSD1306_BLACK);
    display.drawLine(72 + gleam, 40, 78 + gleam, 18, SSD1306_BLACK);
    display.drawLine(73 + gleam, 40, 79 + gleam, 18, SSD1306_BLACK);
  }

  display.fillRoundRect(22, 10, 32, 3, 1, SSD1306_WHITE);

  display.drawLine(58, 52, 74, 50, SSD1306_WHITE);
  display.drawLine(74, 50, 78, 46, SSD1306_WHITE);
  display.drawLine(72, 50, 84, 56, SSD1306_WHITE);

  int sStep = frame % 16;
  int sX = 86 + (sStep / 2);
  int sY = 56 - sStep;
  if (sY >= 10) {
    display.drawCircle(sX, sY, 2 + (sStep / 6), SSD1306_WHITE);
  }
}

// 6. Sleepy Face (Drooping closed eye curves, cartoon breathing snot bubble that expands and pops, drifting Zzz)
void drawSleepyFace(int frame) {
  display.clearDisplay();

  for (int t = 0; t < 3; t++) {
    display.drawCircle(36, 26, 14 + t, SSD1306_WHITE);
    display.drawCircle(92, 26, 14 + t, SSD1306_WHITE);
  }
  display.fillRect(16, 12, 96, 16, SSD1306_BLACK);

  display.fillRoundRect(20, 20, 32, 2, 1, SSD1306_WHITE);
  display.fillRoundRect(76, 20, 32, 2, 1, SSD1306_WHITE);

  int bCycle = frame % 28;
  if (bCycle < 24) {
    int bR = 2 + (bCycle * 7 / 24);
    display.drawCircle(68 + bR / 2, 45 - bR / 2, bR, SSD1306_WHITE);
    display.drawPixel(68 + bR / 2 - bR / 3, 45 - bR / 2 - bR / 3, SSD1306_WHITE);
  } else {
    display.drawPixel(73, 40, SSD1306_WHITE);
    display.drawPixel(77, 37, SSD1306_WHITE);
    display.drawPixel(75, 45, SSD1306_WHITE);
  }

  int z1 = (frame * 2) % 40;
  int z2 = (frame * 2 + 14) % 40;
  int z3 = (frame * 2 + 28) % 40;

  display.setTextWrap(false);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(92 + (int)(sinf(z1 * 0.25f) * 4.0f), 32 - z1);
  display.print("z");
  display.setCursor(102 + (int)(sinf(z2 * 0.25f) * 4.0f), 28 - z2);
  display.print("Z");
  display.setTextSize(2);
  display.setCursor(112 + (int)(sinf(z3 * 0.25f) * 4.0f), 22 - z3);
  display.print("Z");
  display.setTextWrap(true);
  display.setTextSize(1);

  display.fillCircle(58, 48, 3, SSD1306_WHITE);
  display.fillCircle(58, 48, 2, SSD1306_BLACK);
}

// 7. Angry Face (Furrowed V-brows, intense piercing eyes, clenched teeth grimace, rage vein & puffing steam)
void drawAngryFace(int frame) {
  display.clearDisplay();

  int shake = (frame % 2 == 0) ? 1 : -1;

  for (int i = 0; i < 4; i++) {
    display.drawLine(18 + shake, 10 + i, 56 + shake, 20 + i, SSD1306_WHITE);
    display.drawLine(110 + shake, 10 + i, 72 + shake, 20 + i, SSD1306_WHITE);
  }

  display.fillRoundRect(22 + shake, 20, 32, 22, 6, SSD1306_WHITE);
  display.fillRoundRect(74 + shake, 20, 32, 22, 6, SSD1306_WHITE);
  display.fillTriangle(38 + shake, 20, 54 + shake, 20, 54 + shake, 28, SSD1306_BLACK);
  display.fillTriangle(74 + shake, 20, 90 + shake, 20, 74 + shake, 28, SSD1306_BLACK);

  display.fillCircle(36 + shake, 29, 4, SSD1306_BLACK);
  display.fillCircle(92 + shake, 29, 4, SSD1306_BLACK);

  if ((frame % 6) < 4) {
    int vx = 112 + shake, vy = 8;
    display.drawLine(vx, vy, vx + 8, vy, SSD1306_WHITE);
    display.drawLine(vx + 4, vy - 4, vx + 4, vy + 4, SSD1306_WHITE);
    display.drawLine(vx, vy - 4, vx + 8, vy + 4, SSD1306_WHITE);
    display.drawLine(vx, vy + 4, vx + 8, vy - 4, SSD1306_WHITE);
  }

  int sR = 2 + (frame % 4);
  display.drawCircle(8 + shake, 30, sR, SSD1306_WHITE);
  display.drawCircle(120 + shake, 30, sR, SSD1306_WHITE);

  display.fillRoundRect(48 + shake, 48, 32, 10, 3, SSD1306_WHITE);
  display.drawFastHLine(48 + shake, 53, 32, SSD1306_BLACK);
  for (int tx = 54 + shake; tx < 78 + shake; tx += 6) {
    display.drawFastVLine(tx, 48, 10, SSD1306_BLACK);
  }
}

// 8. Sad Face (Sorrowful brows, glassy tear-filled eyes with water wobble, rolling teardrop & quivering pout)
void drawSadFace(int frame) {
  display.clearDisplay();

  for (int i = 0; i < 3; i++) {
    display.drawLine(20, 18 - i, 54, 12 - i, SSD1306_WHITE);
    display.drawLine(108, 18 - i, 74, 12 - i, SSD1306_WHITE);
  }

  display.fillRoundRect(20, 18, 36, 30, 10, SSD1306_WHITE);
  display.fillRoundRect(72, 18, 36, 30, 10, SSD1306_WHITE);

  int wave = (frame % 6 < 3) ? 1 : 0;
  display.fillCircle(38, 34 + wave, 7, SSD1306_BLACK);
  display.fillCircle(90, 34 + wave, 7, SSD1306_BLACK);

  display.fillCircle(35, 27, 3, SSD1306_WHITE);
  display.fillCircle(87, 27, 3, SSD1306_WHITE);
  display.fillCircle(41, 35, 2, SSD1306_WHITE);
  display.fillCircle(93, 35, 2, SSD1306_WHITE);

  int tearStage = frame % 22;
  int tearY = 36 + tearStage * 22 / 22;
  display.fillCircle(92, tearY, 3, SSD1306_WHITE);
  display.fillTriangle(92 - 3, tearY, 92 + 3, tearY, 92, tearY - 4, SSD1306_WHITE);
  if (tearStage >= 20) {
    display.drawPixel(90, 60, SSD1306_WHITE);
    display.drawPixel(94, 60, SSD1306_WHITE);
  }

  int lipTremble = (frame % 4 < 2) ? 0 : 1;
  display.drawCircle(64, 58 + lipTremble, 10, SSD1306_WHITE);
  display.fillRect(50, 58 + lipTremble, 28, 12, SSD1306_BLACK);
}

// 9. Surprised Face (Shock jolt, high-shot eyebrows, huge popped eyes with shaking pupils, dropped jaw & sweat drop)
void drawSurprisedFace(int frame) {
  display.clearDisplay();

  int popY = (frame % 12 < 3) ? -2 : 0;

  display.fillRoundRect(22, 6 + popY, 32, 3, 1, SSD1306_WHITE);
  display.fillRoundRect(74, 6 + popY, 32, 3, 1, SSD1306_WHITE);

  display.fillRoundRect(20, 12 + popY, 36, 36, 12, SSD1306_WHITE);
  display.fillRoundRect(72, 12 + popY, 36, 36, 12, SSD1306_WHITE);

  int sShk = (frame % 2 == 0) ? 1 : -1;
  display.fillCircle(38 + sShk, 30 + popY, 4, SSD1306_BLACK);
  display.fillCircle(90 + sShk, 30 + popY, 4, SSD1306_BLACK);
  display.drawPixel(37 + sShk, 29 + popY, SSD1306_WHITE);
  display.drawPixel(89 + sShk, 29 + popY, SSD1306_WHITE);

  display.fillRoundRect(56, 44 + popY, 16, 18, 7, SSD1306_WHITE);
  display.fillRoundRect(58, 46 + popY, 12, 14, 5, SSD1306_BLACK);

  int swY = 16 + (frame % 16);
  display.fillCircle(116, swY, 3, SSD1306_WHITE);
  display.fillTriangle(113, swY, 119, swY, 116, swY - 5, SSD1306_WHITE);
}

// 10. Laughing Face (Belly laugh bounce, tight squint eyes > <, projectile tears of joy, vibrating mouth & tongue)
void drawLaughingFace(int frame) {
  display.clearDisplay();

  int bounce = (frame % 4 < 2) ? 0 : 3;

  for (int i = -1; i <= 1; i++) {
    display.drawLine(22, 22 + bounce + i, 44, 32 + bounce + i, SSD1306_WHITE);
    display.drawLine(44, 32 + bounce + i, 22, 42 + bounce + i, SSD1306_WHITE);

    display.drawLine(106, 22 + bounce + i, 84, 32 + bounce + i, SSD1306_WHITE);
    display.drawLine(84, 32 + bounce + i, 106, 42 + bounce + i, SSD1306_WHITE);
  }

  int t1 = frame % 8;
  int t2 = (frame + 4) % 8;
  display.fillCircle(14 - t1, 28 - t1 / 2, 2, SSD1306_WHITE);
  display.fillCircle(12 - t2, 36 + t2 / 2, 2, SSD1306_WHITE);
  display.fillCircle(114 + t1, 28 - t1 / 2, 2, SSD1306_WHITE);
  display.fillCircle(116 + t2, 36 + t2 / 2, 2, SSD1306_WHITE);

  display.fillRoundRect(46, 38 + bounce, 36, 22, 10, SSD1306_WHITE);
  display.fillRoundRect(48, 40 + bounce, 32, 18, 8, SSD1306_BLACK);
  display.fillCircle(64, 52 + bounce, 8, SSD1306_WHITE);
}

// 11. Confused Face (One brow raised sky-high, one eye squinting, wavy squiggly mouth & animated floating '?')
void drawConfusedFace(int frame) {
  display.clearDisplay();

  display.fillRoundRect(22, 14, 32, 4, 2, SSD1306_WHITE);
  display.fillRoundRect(74, 5, 32, 4, 2, SSD1306_WHITE);

  display.fillRoundRect(20, 20, 36, 28, 8, SSD1306_WHITE);
  display.fillCircle(40, 32, 6, SSD1306_BLACK);
  display.fillCircle(38, 30, 2, SSD1306_WHITE);

  display.fillRoundRect(74, 15, 32, 18, 6, SSD1306_WHITE);
  display.fillCircle(90, 24, 4, SSD1306_BLACK);

  int qBob = (frame % 8 < 4) ? 0 : 2;
  int qx = 114, qy = 6 + qBob;
  display.drawCircle(qx + 3, qy + 3, 3, SSD1306_WHITE);
  display.fillRect(qx - 1, qy + 3, 4, 4, SSD1306_BLACK);
  display.drawLine(qx + 3, qy + 6, qx + 3, qy + 8, SSD1306_WHITE);
  display.drawPixel(qx + 3, qy + 11, SSD1306_WHITE);

  display.drawLine(48, 52, 56, 49, SSD1306_WHITE);
  display.drawLine(56, 49, 64, 55, SSD1306_WHITE);
  display.drawLine(64, 55, 72, 49, SSD1306_WHITE);
  display.drawLine(72, 49, 80, 53, SSD1306_WHITE);
}

// 12. Dizzy Face (Hypnotic spinning spiral eyes, orbiting cartoon stars around head, loopy mouth & tongue)
void drawDizzyFace(int frame) {
  display.clearDisplay();

  int rot = (frame * 35) % 360;
  float rad = rot * 3.14159f / 180.0f;

  for (int side = 0; side < 2; side++) {
    int cx = (side == 0) ? 38 : 90;
    int cy = 32;

    display.drawCircle(cx, cy, 16, SSD1306_WHITE);
    display.drawCircle(cx, cy, 15, SSD1306_WHITE);

    for (int a = 0; a < 3; a++) {
      float ang = rad + a * 2.094f;
      int x1 = cx + (int)(cosf(ang) * 4.0f);
      int y1 = cy + (int)(sinf(ang) * 4.0f);
      int x2 = cx + (int)(cosf(ang + 0.5f) * 8.0f);
      int y2 = cy + (int)(sinf(ang + 0.5f) * 8.0f);
      int x3 = cx + (int)(cosf(ang + 1.0f) * 13.0f);
      int y3 = cy + (int)(sinf(ang + 1.0f) * 13.0f);
      display.drawLine(cx, cy, x1, y1, SSD1306_WHITE);
      display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
      display.drawLine(x2, y2, x3, y3, SSD1306_WHITE);
    }
  }

  float starOrbit = (frame * 12) * 3.14159f / 180.0f;
  for (int s = 0; s < 3; s++) {
    float sAng = starOrbit + s * 2.094f;
    int sx = 64 + (int)(cosf(sAng) * 48.0f);
    int sy = 12 + (int)(sinf(sAng) * 7.0f);

    display.drawLine(sx - 3, sy, sx + 3, sy, SSD1306_WHITE);
    display.drawLine(sx, sy - 3, sx, sy + 3, SSD1306_WHITE);
    display.drawPixel(sx, sy, SSD1306_WHITE);
  }

  display.drawLine(50, 52, 58, 49, SSD1306_WHITE);
  display.drawLine(58, 49, 66, 54, SSD1306_WHITE);
  display.drawLine(66, 54, 76, 50, SSD1306_WHITE);

  display.fillRoundRect(68, 51, 8, 9, 3, SSD1306_WHITE);
  display.drawLine(72, 51, 72, 57, SSD1306_BLACK);
}

// 13. Torch Mode (100% All Pixels ON at Maximum Brightness)
void drawTorchMode() {
  display.fillScreen(SSD1306_WHITE);
}

// 13b. Temp & Battery Live Telemetry Dashboard (10k NTC + VDR)
void drawStatsFace() {
  display.clearDisplay();
  display.setTextWrap(false);
  display.setTextColor(SSD1306_WHITE);

  // Header
  display.setFont(NULL);
  display.setTextSize(1);
  display.setCursor(22, 3);
  display.print("TEMP & BATTERY");
  display.drawFastHLine(4, 13, 120, SSD1306_WHITE);

  // Left Card: Temperature (10k NTC)
  display.drawRoundRect(1, 16, 61, 47, 4, SSD1306_WHITE);
  display.drawRoundRect(11, 19, 5, 8, 2, SSD1306_WHITE);
  display.fillCircle(13, 28, 3, SSD1306_WHITE);
  display.drawFastVLine(13, 22, 6, SSD1306_WHITE);
  display.setCursor(22, 21);
  display.print("TEMP");

  if (ntcConnected) {
    char tBuf[10];
    snprintf(tBuf, sizeof(tBuf), "%.1f", currentTempC);
    display.setFont(FONT_BOLD_9PT);
    display.setCursor(6, 46);
    display.print(tBuf);
    int16_t cx = display.getCursorX();
    display.setFont(NULL);
    display.drawCircle(cx + 2, 35, 1, SSD1306_WHITE);
    display.setCursor(cx + 5, 38);
    display.print("C");

    const char *tState = (currentTempC < 18.0f) ? "COOL" : ((currentTempC <= 32.0f) ? "NORMAL" : "WARM");
    int sw = strlen(tState) * 6;
    display.setCursor(1 + (61 - sw) / 2, 53);
    display.print(tState);
  } else {
    display.setFont(FONT_BOLD_9PT);
    display.setCursor(12, 46);
    display.print("--.-");
    display.setFont(NULL);
    display.setCursor(13, 53);
    display.print("NO NTC");
  }

  // Right Card: Battery % & Voltage (VDR)
  display.drawRoundRect(65, 16, 62, 47, 4, SSD1306_WHITE);
  display.drawRoundRect(73, 20, 20, 9, 2, SSD1306_WHITE);
  display.fillRect(93, 22, 2, 5, SSD1306_WHITE);
  if (batConnected) {
    int fillW = (currentBatPct * 16 + 50) / 100;
    if (fillW > 0) display.fillRect(75, 22, fillW, 5, SSD1306_WHITE);
  }
  display.setCursor(100, 21);
  display.print("BAT");

  if (batConnected) {
    char bBuf[8];
    snprintf(bBuf, sizeof(bBuf), "%d%%", currentBatPct);
    display.setFont(FONT_BOLD_9PT);
    int16_t x1, y1;
    uint16_t w1, h1;
    display.getTextBounds(bBuf, 0, 0, &x1, &y1, &w1, &h1);
    display.setCursor(65 + (62 - (int)w1) / 2 - x1, 46);
    display.print(bBuf);

    display.setFont(NULL);
    char vBuf[10];
    snprintf(vBuf, sizeof(vBuf), "%.2fV", currentBatVolt);
    int vw = strlen(vBuf) * 6;
    display.setCursor(65 + (62 - vw) / 2, 53);
    display.print(vBuf);
  } else {
    display.setFont(FONT_BOLD_9PT);
    display.setCursor(82, 46);
    display.print("--%");
    display.setFont(NULL);
    display.setCursor(78, 53);
    display.print("NO BAT");
  }

  display.setFont(NULL);
  display.setTextSize(1);
  display.setTextWrap(true);
}

// 14. Happy Birthday (Screen 1: HAPPY -> Screen 2: BIRTHDAY -> Screen 3: Custom Name -> Screen 4: Cake)
void drawBirthdayFace(int frame) {
  display.clearDisplay();

  unsigned long t = (millis() - faceStartTime) % 8800;

  String name = bdayName;
  name.trim();
  if (name.length() == 0) name = "BUDDY";
  if (name.length() > 10) name = name.substring(0, 10);
  name.toUpperCase();
  int nameLen = name.length();

  if (t < 2200) {
    display.setTextColor(SSD1306_WHITE);

    display.drawFastHLine(18, 6, 92, SSD1306_WHITE);
    display.fillCircle(64, 6, 2, SSD1306_WHITE);
    display.drawFastHLine(18, 57, 92, SSD1306_WHITE);
    display.fillCircle(64, 57, 2, SSD1306_WHITE);

    display.fillCircle(12, 30, 6, SSD1306_WHITE);
    display.fillTriangle(12, 36, 10, 39, 14, 39, SSD1306_WHITE);
    display.drawLine(12, 39, 10, 48, SSD1306_WHITE);

    display.fillCircle(116, 26, 6, SSD1306_WHITE);
    display.fillTriangle(116, 32, 114, 35, 118, 35, SSD1306_WHITE);
    display.drawLine(116, 35, 118, 45, SSD1306_WHITE);

    display.setTextSize(2);
    int bobY = 24 + ((frame % 6 < 3) ? 0 : 2);
    display.setCursor(34, bobY);
    display.print("HAPPY");

    for (int i = 0; i < 8; i++) {
      int cx = (i * 17 + frame * 3) % 128;
      int cy = (i * 11 + frame * 2) % 64;
      if (cx > 18 && cx < 110 && (cy < 18 || cy > 44)) {
        display.drawPixel(cx, cy, SSD1306_WHITE);
      }
    }

  } else if (t < 4400) {
    display.setTextColor(SSD1306_WHITE);

    display.drawFastHLine(10, 8, 108, SSD1306_WHITE);
    display.drawFastHLine(10, 55, 108, SSD1306_WHITE);

    display.fillTriangle(6, 58, 6, 48, 14, 58, SSD1306_WHITE);
    display.drawLine(12, 50, 24, 38, SSD1306_WHITE);
    display.drawLine(14, 52, 28, 44, SSD1306_WHITE);
    display.drawPixel(25, 36, SSD1306_WHITE);
    display.drawPixel(29, 42, SSD1306_WHITE);

    display.fillTriangle(122, 58, 122, 48, 114, 58, SSD1306_WHITE);
    display.drawLine(116, 50, 104, 38, SSD1306_WHITE);
    display.drawLine(114, 52, 100, 44, SSD1306_WHITE);
    display.drawPixel(103, 36, SSD1306_WHITE);
    display.drawPixel(99, 42, SSD1306_WHITE);

    display.setTextSize(2);
    int bobY = 24 + ((frame % 6 < 3) ? 0 : 2);
    display.setCursor(16, bobY);
    display.print("BIRTHDAY");

    for (int i = 0; i < 10; i++) {
      int sx = (i * 13 + frame * 4) % 128;
      int sy = (i * 7 + frame * 3) % 20 + 2;
      display.drawPixel(sx, sy, SSD1306_WHITE);
    }

  } else if (t < 6600) {
    display.setTextColor(SSD1306_WHITE);

    for (int i = 0; i < 128; i += 4) {
      if ((frame + i) % 8 < 4) {
        display.drawPixel(i, 2, SSD1306_WHITE);
        display.drawPixel(i, 61, SSD1306_WHITE);
      }
    }
    for (int i = 0; i < 64; i += 4) {
      if ((frame + i) % 8 < 4) {
        display.drawPixel(2, i, SSD1306_WHITE);
        display.drawPixel(125, i, SSD1306_WHITE);
      }
    }

    int bobY = 14 + ((frame % 4 < 2) ? 0 : 2);
    if (nameLen <= 5) {
      display.setTextSize(3);
      int textW = nameLen * 18;
      int nameX = (128 - textW) / 2;
      display.setCursor(nameX, bobY);
      display.print(name);
    } else {
      display.setTextSize(2);
      int textW = nameLen * 12;
      int nameX = (128 - textW) / 2;
      display.setCursor(nameX, bobY + 2);
      display.print(name);
    }

    int pulse = (frame % 6 < 3) ? 0 : 3;
    drawHeart(64, 49, 13 + pulse);

    display.drawPixel(38, 48, SSD1306_WHITE);
    display.drawPixel(37, 48, SSD1306_WHITE);
    display.drawPixel(39, 48, SSD1306_WHITE);
    display.drawPixel(38, 47, SSD1306_WHITE);
    display.drawPixel(38, 49, SSD1306_WHITE);

    display.drawPixel(90, 48, SSD1306_WHITE);
    display.drawPixel(89, 48, SSD1306_WHITE);
    display.drawPixel(91, 48, SSD1306_WHITE);
    display.drawPixel(90, 47, SSD1306_WHITE);
    display.drawPixel(90, 49, SSD1306_WHITE);

  } else {
    display.setTextColor(SSD1306_WHITE);

    display.fillRoundRect(44, 46, 40, 9, 2, SSD1306_WHITE);
    display.fillRoundRect(50, 37, 28, 9, 2, SSD1306_WHITE);
    display.fillRoundRect(56, 29, 16, 8, 2, SSD1306_WHITE);

    display.drawPixel(48, 48, SSD1306_BLACK);
    display.drawPixel(56, 48, SSD1306_BLACK);
    display.drawPixel(64, 48, SSD1306_BLACK);
    display.drawPixel(72, 48, SSD1306_BLACK);

    display.fillRect(63, 21, 3, 8, SSD1306_WHITE);

    int fl = frame % 4;
    int fx = 64 + (fl == 1 ? -1 : (fl == 3 ? 1 : 0));
    display.fillCircle(fx, 17, 2, SSD1306_WHITE);
    display.drawPixel(fx, 14, SSD1306_WHITE);

    display.drawFastHLine(36, 56, 56, SSD1306_WHITE);

    display.setTextSize(1);
    display.setCursor(22, 2);
    display.print("Happy Birthday");

    int headerNameX = (128 - nameLen * 6) / 2;
    display.setCursor(headerNameX, 12);
    display.print(name);

    for (int i = 0; i < 10; i++) {
      int px = (i * 13 + frame * 3) % 128;
      int py = (i * 7 + frame * 2) % 40 + 16;
      if (px < 40 || px > 88) {
        display.drawPixel(px, py, SSD1306_WHITE);
      }
    }
  }
}
