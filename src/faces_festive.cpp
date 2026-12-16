#include "app_state.h"

// ==========================================
// DIWALI ANIMATION: Realistic Diya & Progressive Animated Rangoli
// ==========================================
void drawDiwaliFace(int frame) {
  display.clearDisplay();

  unsigned long t = (millis() - faceStartTime) % 11000;

  if (t < 2200) {
    display.setTextColor(SSD1306_WHITE);

    display.drawFastHLine(16, 4, 96, SSD1306_WHITE);
    display.fillCircle(64, 4, 2, SSD1306_WHITE);
    display.drawPixel(64, 1, SSD1306_WHITE);
    display.drawPixel(64, 7, SSD1306_WHITE);

    display.drawFastHLine(16, 59, 96, SSD1306_WHITE);
    display.fillCircle(64, 59, 2, SSD1306_WHITE);
    display.drawPixel(64, 56, SSD1306_WHITE);
    display.drawPixel(64, 62, SSD1306_WHITE);

    if (frame % 2 == 0) {
      display.drawPixel(6, 6, SSD1306_WHITE);
      display.drawPixel(121, 6, SSD1306_WHITE);
      display.drawPixel(6, 57, SSD1306_WHITE);
      display.drawPixel(121, 57, SSD1306_WHITE);
    }

    display.setFont(FONT_BOLD_9PT);
    display.setTextSize(1);
    int16_t x1, y1;
    uint16_t w1, h1;
    display.getTextBounds("HAPPY", 0, 0, &x1, &y1, &w1, &h1);
    int happyX = (128 - w1) / 2 - x1;
    display.setCursor(happyX, 24);
    display.print("HAPPY");

    display.getTextBounds("DIWALI", 0, 0, &x1, &y1, &w1, &h1);
    int diwaliX = (128 - w1) / 2 - x1;
    display.setCursor(diwaliX, 48);
    display.print("DIWALI");

    display.setFont(NULL);

    for (int i = 0; i < 4; i++) {
      int sx = (i < 2) ? (10 + i * 4) : (114 + (i - 2) * 4);
      int sy = 24 + ((i % 2 == 0) ? -6 : 14);
      if ((frame + i) % 3 < 2) display.drawPixel(sx, sy, SSD1306_WHITE);
    }

  } else if (t < 5200) {
    unsigned long dt = t - 2200;
    const int cx = 64, cy = 44;

    display.fillRoundRect(cx - 10, cy + 9, 20, 4, 1, SSD1306_WHITE);
    display.drawFastHLine(cx - 13, cy + 13, 26, SSD1306_WHITE);

    for (int dy = 0; dy <= 12; dy++) {
      float u = dy / 12.0f;
      int w = (int)(23.0f - 13.0f * u * u);
      display.drawFastHLine(cx - w, cy - 3 + dy, 2 * w + 1, SSD1306_WHITE);
    }

    display.drawFastHLine(cx - 16, cy + 3, 33, SSD1306_BLACK);
    for (int d = -12; d <= 12; d += 4) {
      display.drawPixel(cx + d, cy + 5, SSD1306_BLACK);
    }

    display.fillRoundRect(cx - 24, cy - 5, 48, 5, 2, SSD1306_WHITE);
    display.fillRoundRect(cx - 19, cy - 4, 38, 3, 1, SSD1306_BLACK);

    display.drawFastVLine(cx - 1, cy - 10, 7, SSD1306_WHITE);
    display.drawFastVLine(cx, cy - 10, 7, SSD1306_WHITE);
    display.drawFastVLine(cx + 1, cy - 10, 7, SSD1306_WHITE);

    float sway = 2.4f * sinf(dt * 0.0035f) + 0.8f * sinf(dt * 0.008f);
    float flameH = 18.0f + 3.0f * sinf(dt * 0.005f);
    int wickY = cy - 10;

    for (int h = 0; h <= (int)flameH; h++) {
      float v = (float)h / flameH;
      float w = 5.6f * sinf(v * 3.14159f) * (1.3f - 0.6f * v);
      int fx = cx + (int)(sway * v * v);
      int fy = wickY - h;

      if (w > 0.4f) {
        display.drawFastHLine(fx - (int)w, fy, (int)(2 * w) + 1, SSD1306_WHITE);
      } else {
        display.drawPixel(fx, fy, SSD1306_WHITE);
      }

      if (h >= 2 && h <= 8 && w > 1.8f) {
        display.drawFastHLine(fx - 1, fy, 3, SSD1306_BLACK);
      }
    }

    int auraR = 15 + (int)(3.0f * sinf(dt * 0.006f));
    int auraY = wickY - 7;
    for (int a = 0; a < 16; a++) {
      float ang = a * 0.3927f;
      int ax = cx + (int)(auraR * cosf(ang));
      int ay = auraY + (int)(auraR * 0.82f * sinf(ang));
      if ((frame + a) % 2 == 0 && ax >= 0 && ax < 128 && ay >= 0 && ay < 64) {
        display.drawPixel(ax, ay, SSD1306_WHITE);
      }
    }

    for (int s = 0; s < 3; s++) {
      int spY = (wickY - (int)flameH - 2) - ((int)(dt * 0.02f + s * 8) % 18);
      int spX = cx + (int)(sway) + ((s % 2 == 0) ? -2 : 2) * (s + 1);
      if (spY >= 0 && spY < 64 && spX >= 0 && spX < 128) {
        display.drawPixel(spX, spY, SSD1306_WHITE);
      }
    }

    display.drawPixel(10, 52, SSD1306_WHITE);
    display.drawPixel(118, 52, SSD1306_WHITE);

  } else if (t < 9000) {
    unsigned long rt = t - 5200;
    float prog = (float)rt / 3800.0f;
    const int cx = 64, cy = 32;

    display.fillCircle(cx, cy, 3, SSD1306_WHITE);

    float p1 = (prog < 0.30f) ? (prog / 0.30f) : 1.0f;
    int maxPetals = (int)(p1 * 8.9f);

    for (int i = 0; i < 8; i++) {
      if (i < maxPetals) {
        float ang = i * 0.7854f;
        float dist = 7.0f * ((i == maxPetals - 1) ? (p1 * 8.0f - i) : 1.0f);
        if (dist > 7.0f) dist = 7.0f;

        int px = cx + (int)(dist * cosf(ang));
        int py = cy + (int)(dist * 0.85f * sinf(ang));
        display.fillCircle(px, py, 2, SSD1306_WHITE);
      }
    }

    if (prog > 0.25f) {
      float p2 = (prog < 0.60f) ? ((prog - 0.25f) / 0.35f) : 1.0f;
      int ring1R = (int)(9.0f + 4.0f * p2);
      display.drawCircle(cx, cy, ring1R, SSD1306_WHITE);

      int peakLen = (int)(13.0f + 8.0f * p2);
      for (int i = 0; i < 8; i++) {
        float ang = i * 0.7854f + 0.3927f;
        int kx = cx + (int)(peakLen * cosf(ang));
        int ky = cy + (int)(peakLen * 0.85f * sinf(ang));

        int inX = cx + (int)(ring1R * cosf(ang));
        int inY = cy + (int)(ring1R * 0.85f * sinf(ang));
        display.drawLine(inX, inY, kx, ky, SSD1306_WHITE);
        display.fillCircle(kx, ky, 1, SSD1306_WHITE);
      }
    }

    if (prog > 0.55f) {
      float p3 = (prog < 0.85f) ? ((prog - 0.55f) / 0.30f) : 1.0f;
      int numLines = (int)(p3 * 8.5f);
      for (int i = 0; i < 8; i++) {
        if (i < numLines) {
          float ang1 = i * 0.7854f + 0.3927f;
          float ang2 = (i + 1) * 0.7854f + 0.3927f;
          int xA = cx + (int)(21 * cosf(ang1));
          int yA = cy + (int)(21 * 0.85f * sinf(ang1));
          int xB = cx + (int)(21 * cosf(ang2));
          int yB = cy + (int)(21 * 0.85f * sinf(ang2));
          display.drawLine(xA, yA, xB, yB, SSD1306_WHITE);
        }
      }

      int sweepAngle = (int)(p3 * 360.0f);
      for (int deg = 0; deg < sweepAngle; deg += 6) {
        float rad = deg * 0.01745f;
        int rx = cx + (int)(25 * cosf(rad));
        int ry = cy + (int)(25 * 0.85f * sinf(rad));
        display.drawPixel(rx, ry, SSD1306_WHITE);
      }
    }

    if (prog > 0.80f) {
      float p4 = (prog - 0.80f) / 0.20f;
      int numDots = (int)(p4 * 16.5f);

      for (int i = 0; i < 16; i++) {
        if (i < numDots) {
          float ang = i * 0.3927f;
          int dx = cx + (int)(29 * cosf(ang));
          int dy = cy + (int)(29 * 0.85f * sinf(ang));
          if (dx >= 0 && dx < 128 && dy >= 0 && dy < 64) {
            display.drawPixel(dx, dy, SSD1306_WHITE);
          }
        }
      }

      if (p4 > 0.5f) {
        display.drawCircle(10, 10, 2, SSD1306_WHITE);
        display.drawCircle(118, 10, 2, SSD1306_WHITE);
        display.drawCircle(10, 54, 2, SSD1306_WHITE);
        display.drawCircle(118, 54, 2, SSD1306_WHITE);
      }
    }

  } else {
    const int cx = 64, cy = 32;

    display.drawCircle(cx, cy, 14, SSD1306_WHITE);
    display.drawCircle(cx, cy, 25, SSD1306_WHITE);

    for (int i = 0; i < 8; i++) {
      float ang = i * 0.7854f;
      int px = cx + (int)(18 * cosf(ang));
      int py = cy + (int)(18 * 0.85f * sinf(ang));
      display.fillCircle(px, py, 2, SSD1306_WHITE);

      float a1 = i * 0.7854f + 0.3927f;
      float a2 = (i + 1) * 0.7854f + 0.3927f;
      int xA = cx + (int)(21 * cosf(a1));
      int yA = cy + (int)(21 * 0.85f * sinf(a1));
      int xB = cx + (int)(21 * cosf(a2));
      int yB = cy + (int)(21 * 0.85f * sinf(a2));
      display.drawLine(xA, yA, xB, yB, SSD1306_WHITE);
    }

    for (int i = 0; i < 16; i++) {
      float ang = i * 0.3927f;
      int dx = cx + (int)(29 * cosf(ang));
      int dy = cy + (int)(29 * 0.85f * sinf(ang));
      if (dx >= 0 && dx < 128 && dy >= 0 && dy < 64) {
        display.drawPixel(dx, dy, SSD1306_WHITE);
      }
    }

    display.fillRoundRect(cx - 8, cy + 1, 16, 5, 2, SSD1306_WHITE);
    display.fillRoundRect(cx - 6, cy + 2, 12, 2, 1, SSD1306_BLACK);
    display.drawFastVLine(cx, cy - 3, 4, SSD1306_WHITE);

    float sway = 1.8f * sinf((millis() - faceStartTime) * 0.005f);
    int flameH = 9 + (int)(2.0f * sinf((millis() - faceStartTime) * 0.007f));
    display.fillTriangle(cx + (int)sway, cy - 3 - flameH, cx - 3, cy - 3, cx + 3, cy - 3, SSD1306_WHITE);
    display.drawPixel(cx + (int)sway, cy - 4 - flameH, SSD1306_WHITE);

    for (int c = 0; c < 4; c++) {
      int cornerX = (c % 2 == 0) ? 12 : 116;
      int cornerY = (c < 2) ? 12 : 52;
      display.fillRoundRect(cornerX - 4, cornerY, 8, 3, 1, SSD1306_WHITE);
      display.drawPixel(cornerX, cornerY - 2, SSD1306_WHITE);
      if ((frame + c) % 2 == 0) display.drawPixel(cornerX, cornerY - 3, SSD1306_WHITE);
    }

    for (int s = 0; s < 8; s++) {
      int sx = 8 + (s * 17 + frame * 3) % 112;
      int sy = 6 + (s * 13 + frame * 2) % 52;
      if ((sx < cx - 32 || sx > cx + 32) && ((frame + s) % 3 < 2)) {
        display.drawPixel(sx, sy, SSD1306_WHITE);
      }
    }
  }
}

// ==========================================
// LORD RAM ANIMATION: Cinematic Slow-Motion Archery with Aerial Firework Finale
// ==========================================
void drawRamFace(int frame) {
  display.clearDisplay();

  unsigned long t = (millis() - faceStartTime) % 6800;

  const int bx = 14;
  const int by = 5;

  int stage = 1;
  if (t < 1100) stage = 1;
  else if (t < 2200) stage = 2;
  else if (t < 2900) stage = 3;
  else if (t < 5000) stage = 4;
  else stage = 5;

  int nockX = 26;
  if (stage == 1) {
    nockX = 26;
  } else if (stage == 2) {
    float p = (t - 1100) / 1100.0f;
    float ease = p * p * (3.0f - 2.0f * p);
    nockX = (int)(26.0f - 12.0f * ease);
  } else if (stage == 3) {
    nockX = 14;
  } else {
    nockX = 26;
  }

  display.drawFastHLine(0, 54, 128, SSD1306_WHITE);
  display.drawPixel(4, 53, SSD1306_WHITE);
  display.drawPixel(28, 53, SSD1306_WHITE);
  display.drawPixel(58, 53, SSD1306_WHITE);
  display.drawPixel(92, 53, SSD1306_WHITE);
  display.drawPixel(122, 53, SSD1306_WHITE);

  int cloud1X = (int)((t / 90) % 160) - 20;
  if (cloud1X >= -20 && cloud1X < 120) {
    display.drawFastHLine(cloud1X, 6, 14, SSD1306_WHITE);
    display.drawFastHLine(cloud1X + 3, 5, 8, SSD1306_WHITE);
  }
  int cloud2X = (int)(((t + 3400) / 110) % 170) - 20;
  if (cloud2X >= -20 && cloud2X < 120) {
    display.drawFastHLine(cloud2X, 12, 12, SSD1306_WHITE);
    display.drawFastHLine(cloud2X + 2, 11, 7, SSD1306_WHITE);
  }

  if ((frame % 3) != 0) display.drawPixel(48, 4, SSD1306_WHITE);
  if ((frame % 4) != 1) display.drawPixel(78, 9, SSD1306_WHITE);
  if ((frame % 3) != 2) display.drawPixel(108, 4, SSD1306_WHITE);
  if ((frame % 5) != 0) display.drawPixel(124, 12, SSD1306_WHITE);

  int haloR = (stage == 3) ? 10 : 9;
  display.drawCircle(bx + 4, by + 12, haloR, SSD1306_WHITE);
  if (stage == 3 && (frame % 2 == 0)) {
    display.drawPixel(bx + 4, by, SSD1306_WHITE);
    display.drawPixel(bx - 8, by + 12, SSD1306_WHITE);
    display.drawPixel(bx + 16, by + 12, SSD1306_WHITE);
  }

  display.fillTriangle(bx + 4, by - 1, bx, by + 6, bx + 8, by + 6, SSD1306_WHITE);
  display.fillRect(bx - 1, by + 6, 11, 2, SSD1306_WHITE);
  display.drawPixel(bx + 4, by - 3, SSD1306_WHITE);

  display.fillCircle(bx + 4, by + 12, 4, SSD1306_WHITE);
  display.drawFastVLine(bx + 4, by + 10, 3, SSD1306_BLACK);
  display.fillRect(bx - 2, by + 13, 3, 7, SSD1306_WHITE);
  display.drawPixel(bx + 8, by + 13, SSD1306_WHITE);

  display.fillRect(bx + 2, by + 17, 5, 3, SSD1306_WHITE);
  display.fillRect(bx, by + 20, 9, 14, SSD1306_WHITE);
  display.drawLine(bx, by + 20, bx + 8, by + 30, SSD1306_BLACK);

  display.fillRect(bx - 5, by + 19, 4, 11, SSD1306_WHITE);
  display.drawLine(bx - 4, by + 19, bx - 7, by + 12, SSD1306_WHITE);
  display.drawLine(bx - 2, by + 19, bx - 5, by + 13, SSD1306_WHITE);
  display.drawPixel(bx - 7, by + 11, SSD1306_WHITE);
  display.drawPixel(bx - 5, by + 12, SSD1306_WHITE);

  display.fillRect(bx - 1, by + 34, 11, 3, SSD1306_WHITE);
  display.fillRect(bx, by + 37, 4, 15, SSD1306_WHITE);
  display.fillRect(bx + 5, by + 37, 4, 15, SSD1306_WHITE);
  display.fillRect(bx - 1, by + 52, 5, 2, SSD1306_WHITE);
  display.fillRect(bx + 5, by + 52, 5, 2, SSD1306_WHITE);

  display.drawLine(bx + 8, by + 22, 31, 32, SSD1306_WHITE);
  display.drawLine(bx + 8, by + 23, 31, 33, SSD1306_WHITE);
  display.fillCircle(31, 32, 2, SSD1306_WHITE);

  if (stage == 1) {
    display.drawLine(bx + 4, by + 24, 25, 32, SSD1306_WHITE);
    display.fillCircle(25, 32, 1, SSD1306_WHITE);
  } else if (stage == 2 || stage == 3) {
    int elbowX = bx - 2;
    int elbowY = by + 25;
    display.drawLine(bx + 2, by + 22, elbowX, elbowY, SSD1306_WHITE);
    display.drawLine(elbowX, elbowY, nockX, 32, SSD1306_WHITE);
    display.fillCircle(nockX, 32, 2, SSD1306_WHITE);
  } else {
    display.drawLine(bx + 2, by + 22, bx + 10, by + 28, SSD1306_WHITE);
    display.drawPixel(bx + 11, by + 29, SSD1306_WHITE);
  }

  int bowTopY = 12, bowBotY = 52;
  int tipX = 26;
  int gripX = (stage == 2 || stage == 3) ? 30 : 31;

  for (int dy = 0; dy <= 20; dy++) {
    float u = dy / 20.0f;
    int wx = (int)(gripX + 13.0f * u - 18.0f * u * u + 0.5f);

    int yUp = 32 - dy;
    if (yUp >= bowTopY) {
      display.drawPixel(wx, yUp, SSD1306_WHITE);
      display.drawPixel(wx - 1, yUp, SSD1306_WHITE);
    }
    int yDown = 32 + dy;
    if (yDown <= bowBotY) {
      display.drawPixel(wx, yDown, SSD1306_WHITE);
      display.drawPixel(wx - 1, yDown, SSD1306_WHITE);
    }
  }

  display.drawPixel(tipX - 1, bowTopY, SSD1306_WHITE);
  display.drawPixel(tipX, bowTopY - 1, SSD1306_WHITE);
  display.drawPixel(tipX - 1, bowBotY, SSD1306_WHITE);
  display.drawPixel(tipX, bowBotY + 1, SSD1306_WHITE);
  display.fillRect(gripX - 2, 30, 3, 5, SSD1306_WHITE);

  if (stage == 2 || stage == 3) {
    display.drawLine(tipX, bowTopY, nockX, 32, SSD1306_WHITE);
    display.drawLine(tipX, bowBotY, nockX, 32, SSD1306_WHITE);
  } else {
    int recoil = (stage == 4 && (t - 2900 < 160)) ? (((frame % 2 == 0) ? 1 : -1)) : 0;
    display.drawLine(tipX + recoil, bowTopY, tipX + recoil, bowBotY, SSD1306_WHITE);
  }

  if (stage == 1) {
    display.drawFastHLine(nockX, 32, 22, SSD1306_WHITE);
    display.fillTriangle(nockX + 26, 32, nockX + 21, 29, nockX + 21, 35, SSD1306_WHITE);

  } else if (stage == 2) {
    display.drawFastHLine(nockX, 32, 24, SSD1306_WHITE);
    display.drawFastHLine(nockX, 33, 24, SSD1306_WHITE);
    display.fillTriangle(nockX + 28, 32, nockX + 23, 29, nockX + 23, 35, SSD1306_WHITE);
    display.drawLine(nockX, 32, nockX - 3, 29, SSD1306_WHITE);
    display.drawLine(nockX, 33, nockX - 3, 36, SSD1306_WHITE);

  } else if (stage == 3) {
    display.drawFastHLine(nockX, 32, 26, SSD1306_WHITE);
    display.drawFastHLine(nockX, 33, 26, SSD1306_WHITE);
    int tipArrowX = nockX + 26;
    display.fillTriangle(tipArrowX + 6, 32, tipArrowX, 28, tipArrowX, 36, SSD1306_WHITE);
    display.drawLine(nockX, 32, nockX - 4, 28, SSD1306_WHITE);
    display.drawLine(nockX, 33, nockX - 4, 37, SSD1306_WHITE);

    int pulse = (frame % 4);
    display.drawCircle(tipArrowX + 6, 32, 3 + pulse, SSD1306_WHITE);
    display.drawPixel(tipArrowX + 11 + pulse, 32, SSD1306_WHITE);
    display.drawPixel(tipArrowX + 6, 32 - 5 - pulse, SSD1306_WHITE);
    display.drawPixel(tipArrowX + 6, 32 + 5 + pulse, SSD1306_WHITE);

  } else if (stage == 4) {
    unsigned long flightTime = t - 2900;
    float progress = (float)flightTime / 2100.0f;

    int arrowHeadX = 36 + (int)(progress * 66.0f);
    int arrowY = 32 - (int)(10.0f * sinf(progress * 1.57f));

    display.drawFastHLine(arrowHeadX - 20, arrowY, 20, SSD1306_WHITE);
    display.drawFastHLine(arrowHeadX - 20, arrowY + 1, 20, SSD1306_WHITE);

    display.fillTriangle(arrowHeadX + 6, arrowY, arrowHeadX, arrowY - 4, arrowHeadX, arrowY + 5, SSD1306_WHITE);
    display.fillTriangle(arrowHeadX, arrowY - 1, arrowHeadX + 3, arrowY, arrowHeadX, arrowY + 2, SSD1306_BLACK);

    display.drawLine(arrowHeadX - 20, arrowY, arrowHeadX - 24, arrowY - 4, SSD1306_WHITE);
    display.drawLine(arrowHeadX - 17, arrowY, arrowHeadX - 21, arrowY - 4, SSD1306_WHITE);
    display.drawLine(arrowHeadX - 20, arrowY + 1, arrowHeadX - 24, arrowY + 5, SSD1306_WHITE);
    display.drawLine(arrowHeadX - 17, arrowY + 1, arrowHeadX - 21, arrowY + 5, SSD1306_WHITE);

    display.drawCircle(arrowHeadX + 6, arrowY, 2 + (frame % 3), SSD1306_WHITE);

    for (int i = 1; i <= 6; i++) {
      int tx = arrowHeadX - 20 - i * 6;
      int ty = arrowY + ((i % 2 == 0) ? -1 : 1) * ((frame + i) % 3);
      if (tx >= 28 && tx < 128) {
        display.drawPixel(tx, ty, SSD1306_WHITE);
        display.drawPixel(tx + 1, arrowY, SSD1306_WHITE);
      }
    }

  } else {
    unsigned long fwTime = t - 5000;
    const int cx = 100, cy = 22;

    if (fwTime < 250) {
      int flashR = (int)((fwTime / 250.0f) * 14.0f);
      display.fillCircle(cx, cy, 3, SSD1306_WHITE);
      display.drawCircle(cx, cy, flashR, SSD1306_WHITE);
      if (flashR > 4) display.drawCircle(cx, cy, flashR - 4, SSD1306_WHITE);

      for (int a = 0; a < 8; a++) {
        float ang = a * 0.785f;
        int sx = cx + (int)((flashR + 4) * cosf(ang));
        int sy = cy + (int)((flashR + 4) * sinf(ang));
        display.drawLine(cx, cy, sx, sy, SSD1306_WHITE);
      }

    } else if (fwTime < 1200) {
      float prog = (fwTime - 250) / 950.0f;
      float ease = prog * (2.0f - prog);
      float maxDist = 28.0f * ease;
      float gravity = 6.0f * prog * prog;

      for (int i = 0; i < 16; i++) {
        float ang = i * 0.3927f;
        float vx = cosf(ang);
        float vy = sinf(ang);

        float spd = 0.85f + 0.3f * ((i * 7) % 5) / 4.0f;
        float d = maxDist * spd;

        int px = cx + (int)(d * vx);
        int py = cy + (int)(d * 0.82f * vy + gravity);

        if (px >= 0 && px < 128 && py >= 0 && py < 54) {
          display.fillRect(px, py, 2, 2, SSD1306_WHITE);

          if (d > 7.0f) {
            int tx1 = cx + (int)((d - 5.0f) * vx);
            int ty1 = cy + (int)((d - 5.0f) * 0.82f * vy + gravity * 0.75f);
            if (tx1 >= 0 && tx1 < 128 && ty1 >= 0 && ty1 < 54)
              display.drawPixel(tx1, ty1, SSD1306_WHITE);
          }
          if (d > 14.0f && ((frame + i) % 2 == 0)) {
            int tx2 = cx + (int)((d - 11.0f) * vx);
            int ty2 = cy + (int)((d - 11.0f) * 0.82f * vy + gravity * 0.5f);
            if (tx2 >= 0 && tx2 < 128 && ty2 >= 0 && ty2 < 54)
              display.drawPixel(tx2, ty2, SSD1306_WHITE);
          }
        }
      }

      if (fwTime >= 500) {
        int mb1R = (int)(((fwTime - 500) / 700.0f) * 8.0f);
        display.drawCircle(76, 14, mb1R, SSD1306_WHITE);
        display.drawPixel(76 + mb1R + 1, 14, SSD1306_WHITE);
        display.drawPixel(76 - mb1R - 1, 14, SSD1306_WHITE);
        display.drawPixel(76, 14 - mb1R - 1, SSD1306_WHITE);
        display.drawPixel(76, 14 + mb1R + 1, SSD1306_WHITE);
      }
      if (fwTime >= 700) {
        int mb2R = (int)(((fwTime - 700) / 500.0f) * 7.0f);
        display.drawCircle(118, 32, mb2R, SSD1306_WHITE);
        display.drawPixel(118 + mb2R, 32, SSD1306_WHITE);
        display.drawPixel(118 - mb2R, 32, SSD1306_WHITE);
        display.drawPixel(118, 32 - mb2R, SSD1306_WHITE);
        display.drawPixel(118, 32 + mb2R, SSD1306_WHITE);
      }

    } else {
      unsigned long fallTime = fwTime - 1200;
      float fallProg = fallTime / 600.0f;

      for (int i = 0; i < 22; i++) {
        int sx = cx - 24 + ((i * 11) % 52) + (int)(2.0f * sinf(i * 1.3f + frame * 0.4f));
        int sy = cy + 2 + (int)(fallProg * (24.0f + ((i * 5) % 18)));

        if (sx >= 0 && sx < 128 && sy >= 0 && sy < 54) {
          if ((frame + i) % 3 < 2) {
            display.drawPixel(sx, sy, SSD1306_WHITE);
            if ((i % 4 == 0) && (fallTime < 400)) {
              display.drawPixel(sx - 1, sy, SSD1306_WHITE);
              display.drawPixel(sx + 1, sy, SSD1306_WHITE);
              display.drawPixel(sx, sy - 1, SSD1306_WHITE);
              display.drawPixel(sx, sy + 1, SSD1306_WHITE);
            }
          }
        }
      }
    }
  }
}

// ==========================================
// FIREWORKS / PATAKE ANIMATION (5 Phases)
// ==========================================
void drawFireworksFace(int frame) {
  display.clearDisplay();
  int phase = (frame / 25) % 5;

  if (phase == 0) {
    int progress = frame % 25;
    int rocketY;

    if (progress < 15) {
      rocketY = 60 - (progress * 4);
      display.fillRect(62, rocketY, 4, 8, SSD1306_WHITE);
      display.fillTriangle(60, rocketY, 64, rocketY - 5, 68, rocketY, SSD1306_WHITE);
      for (int t = 1; t <= 6; t++) {
        int ty = rocketY + 8 + t * 3;
        if (ty < 64 && (frame + t) % 2 == 0) {
          display.drawPixel(63 + (t % 3 - 1), ty, SSD1306_WHITE);
          display.drawPixel(64, ty, SSD1306_WHITE);
        }
      }
      int flk = frame % 3;
      display.fillCircle(64, rocketY + 10, 2 + flk, SSD1306_WHITE);
    } else {
      int burstFrame = progress - 15;
      int burstR = burstFrame * 3 + 2;
      int bx2 = 64, by2 = 10;
      for (int i = 0; i < 12; i++) {
        int dx = 0, dy = 0;
        switch (i % 12) {
          case 0: dx = burstR; dy = 0; break;
          case 1: dx = burstR * 87 / 100; dy = -burstR / 2; break;
          case 2: dx = burstR / 2; dy = -burstR * 87 / 100; break;
          case 3: dx = 0; dy = -burstR; break;
          case 4: dx = -burstR / 2; dy = -burstR * 87 / 100; break;
          case 5: dx = -burstR * 87 / 100; dy = -burstR / 2; break;
          case 6: dx = -burstR; dy = 0; break;
          case 7: dx = -burstR * 87 / 100; dy = burstR / 2; break;
          case 8: dx = -burstR / 2; dy = burstR * 87 / 100; break;
          case 9: dx = 0; dy = burstR; break;
          case 10: dx = burstR / 2; dy = burstR * 87 / 100; break;
          case 11: dx = burstR * 87 / 100; dy = burstR / 2; break;
        }
        int ex = bx2 + dx;
        int ey = by2 + dy;
        if (ex >= 0 && ex < 128 && ey >= 0 && ey < 64) {
          display.drawLine(bx2, by2, ex, ey, SSD1306_WHITE);
          display.fillCircle(ex, ey, 1, SSD1306_WHITE);
        }
      }
      if (burstFrame < 3)
        display.fillCircle(bx2, by2, 4 - burstFrame, SSD1306_WHITE);
    }

    display.drawFastHLine(0, 62, 128, SSD1306_WHITE);

  } else if (phase == 1) {
    for (int b = 0; b < 3; b++) {
      int bx2 = 20 + (b * 43 + (frame / 4) * 17) % 88;
      int by2 = 8 + (b * 19 + (frame / 4) * 7) % 30;
      int age = (frame + b * 8) % 12;

      if (age < 10) {
        int r = age * 2 + 2;
        for (int i = 0; i < 8; i++) {
          int dx = 0, dy = 0;
          switch (i) {
            case 0: dx = r; dy = 0; break;
            case 1: dx = r * 7 / 10; dy = -r * 7 / 10; break;
            case 2: dx = 0; dy = -r; break;
            case 3: dx = -r * 7 / 10; dy = -r * 7 / 10; break;
            case 4: dx = -r; dy = 0; break;
            case 5: dx = -r * 7 / 10; dy = r * 7 / 10; break;
            case 6: dx = 0; dy = r; break;
            case 7: dx = r * 7 / 10; dy = r * 7 / 10; break;
          }
          int px = bx2 + dx;
          int py = by2 + dy;
          if (px >= 0 && px < 128 && py >= 0 && py < 64) {
            display.drawPixel(px, py, SSD1306_WHITE);
            if (age < 6 && px + 1 < 128) display.drawPixel(px + 1, py, SSD1306_WHITE);
          }
        }
        if (age < 3)
          display.fillCircle(bx2, by2, 3 - age, SSD1306_WHITE);
      }
    }

    for (int i = 0; i < 20; i++) {
      int sx = (i * 7 + frame * 5) % 128;
      int sy = (i * 13 + frame * 3) % 50 + 5;
      if ((frame + i) % 4 < 2)
        display.drawPixel(sx, sy, SSD1306_WHITE);
    }

    display.drawFastHLine(0, 62, 128, SSD1306_WHITE);

  } else if (phase == 2) {
    int cx = 64, cy = 32;
    display.fillCircle(cx, cy, 2, SSD1306_WHITE);

    for (int i = 0; i < 16; i++) {
      int seed = (frame * 7 + i * 13) % 100;
      int len = 4 + seed % 12;
      int angle_idx = (frame * 3 + i * 23) % 16;
      int dx = 0, dy = 0;
      switch (angle_idx) {
        case 0:  dx = len; dy = 0; break;
        case 1:  dx = len * 92 / 100; dy = -len * 38 / 100; break;
        case 2:  dx = len * 71 / 100; dy = -len * 71 / 100; break;
        case 3:  dx = len * 38 / 100; dy = -len * 92 / 100; break;
        case 4:  dx = 0; dy = -len; break;
        case 5:  dx = -len * 38 / 100; dy = -len * 92 / 100; break;
        case 6:  dx = -len * 71 / 100; dy = -len * 71 / 100; break;
        case 7:  dx = -len * 92 / 100; dy = -len * 38 / 100; break;
        case 8:  dx = -len; dy = 0; break;
        case 9:  dx = -len * 92 / 100; dy = len * 38 / 100; break;
        case 10: dx = -len * 71 / 100; dy = len * 71 / 100; break;
        case 11: dx = -len * 38 / 100; dy = len * 92 / 100; break;
        case 12: dx = 0; dy = len; break;
        case 13: dx = len * 38 / 100; dy = len * 92 / 100; break;
        case 14: dx = len * 71 / 100; dy = len * 71 / 100; break;
        case 15: dx = len * 92 / 100; dy = len * 38 / 100; break;
      }
      int ex = cx + dx;
      int ey = cy + dy;
      if (ex >= 0 && ex < 128 && ey >= 0 && ey < 64) {
        display.drawLine(cx, cy, ex, ey, SSD1306_WHITE);
        display.drawPixel(ex, ey, SSD1306_WHITE);
      }
    }

    for (int i = 0; i < 8; i++) {
      int px = cx + ((frame * 3 + i * 17) % 40) - 20;
      int py = cy + ((frame + i * 5) % 20);
      if (px >= 0 && px < 128 && py < 64 && (frame + i) % 3 < 2)
        display.drawPixel(px, py, SSD1306_WHITE);
    }

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(36, 56);
    display.print("SPARKLER");

  } else if (phase == 3) {
    int potX = 60, potY = 56;
    display.fillTriangle(potX, potY, potX + 8, potY, potX + 4, potY - 10, SSD1306_WHITE);
    display.fillRect(potX - 2, potY, 12, 4, SSD1306_WHITE);
    display.drawFastHLine(0, 60, 128, SSD1306_WHITE);

    for (int i = 0; i < 20; i++) {
      int seed = (i * 7 + 3);
      int spread = (seed % 11) - 5;
      int upSpeed = 3 + (seed % 4);
      int age = (frame + i * 3) % 18;

      int py = potY - 12 - (upSpeed * age) + (age * age / 3);
      int px = potX + 4 + (spread * age / 4);

      if (py >= 0 && py < 60 && px >= 0 && px < 128 && age < 16) {
        display.drawPixel(px, py, SSD1306_WHITE);
        if (age < 6 && px + 1 < 128)
          display.drawPixel(px + 1, py, SSD1306_WHITE);
      }
    }

    int fl4 = frame % 3;
    display.fillCircle(potX + 4, potY - 11, 2 + fl4, SSD1306_WHITE);

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(42, 2);
    display.print("~ ANAR ~");

  } else {
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(22, 0);
    display.print("HAPPY DIWALI!");

    for (int r = 0; r < 3; r++) {
      int rx = 20 + r * 40;
      int stage = (frame + r * 8) % 20;

      if (stage < 10) {
        int ry = 55 - stage * 4;
        display.fillRect(rx, ry, 3, 5, SSD1306_WHITE);
        display.fillTriangle(rx - 1, ry, rx + 1, ry - 3, rx + 4, ry, SSD1306_WHITE);
        for (int t = 1; t <= 3; t++) {
          if (ry + 5 + t * 3 < 60)
            display.drawPixel(rx + 1, ry + 5 + t * 3, SSD1306_WHITE);
        }
      } else {
        int burstAge = stage - 10;
        int br = burstAge * 2 + 1;
        int by2 = 55 - 40;
        for (int i = 0; i < 8; i++) {
          int dx = 0, dy = 0;
          switch (i) {
            case 0: dx = br; dy = 0; break;
            case 1: dx = br * 7 / 10; dy = -br * 7 / 10; break;
            case 2: dx = 0; dy = -br; break;
            case 3: dx = -br * 7 / 10; dy = -br * 7 / 10; break;
            case 4: dx = -br; dy = 0; break;
            case 5: dx = -br * 7 / 10; dy = br * 7 / 10; break;
            case 6: dx = 0; dy = br; break;
            case 7: dx = br * 7 / 10; dy = br * 7 / 10; break;
          }
          int px = rx + 1 + dx;
          int py = by2 + dy;
          if (px >= 0 && px < 128 && py >= 8 && py < 60)
            display.drawPixel(px, py, SSD1306_WHITE);
        }
        if (burstAge < 2)
          display.fillCircle(rx + 1, by2, 2, SSD1306_WHITE);
      }
    }

    for (int i = 0; i < 128; i += 5) {
      if ((frame + i) % 4 < 2)
        display.drawPixel(i, 58 + (i % 3), SSD1306_WHITE);
    }

    int fAge = frame % 10;
    for (int i = 0; i < 6; i++) {
      int fpx = 64 + ((i * 5) - 15);
      int fpy = 56 - fAge * 2 + (fAge * fAge / 6);
      if (fpy >= 10 && fpy < 58 && fpx >= 0 && fpx < 128)
        display.drawPixel(fpx, fpy, SSD1306_WHITE);
    }

    display.drawFastHLine(0, 61, 128, SSD1306_WHITE);
  }
}
