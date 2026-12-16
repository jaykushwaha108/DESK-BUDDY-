#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>
#include "config.h"

// ==========================================
// PLAYLIST STRUCT
// ==========================================
struct SlideItem {
  String face;
  int durationSec;
};

// ==========================================
// SHARED HARDWARE & APP OBJECTS
// ==========================================
extern Adafruit_SSD1306 display;
extern WebServer server;
extern DNSServer dnsServer;
extern Preferences prefs;

// Shared built-in font pointers (single copy stored in Flash)
extern const GFXfont *FONT_BOLD_9PT;
extern const GFXfont *FONT_BOLD_24PT;

// Credentials
extern const char *AP_SSID;
extern const char *AP_PASS;
extern const char *OTA_PASS;

// Core Display & Face State
extern String currentFace;
extern String bdayName;
extern unsigned long lastAnimUpdate;
extern unsigned long bootTime;
extern unsigned long faceStartTime;
extern int animFrame;
extern bool oledConnected;

// Wi-Fi & Time Sync State
extern bool wifiEnabled;
extern unsigned long wifiOffTime;
extern bool timeSynced;

// Slideshow State
extern SlideItem playlist[MAX_SLIDES];
extern int playlistCount;
extern bool slideshowActive;
extern int currentSlideIndex;
extern unsigned long slideStartTime;
extern bool inTransition;
extern unsigned long transitionStartTime;
extern int transitionFromIndex;
extern int transitionToIndex;
extern uint8_t slideBufA[1024];
extern uint8_t slideBufB[1024];

// Telemetry Sensor State (NTC + Battery VDR)
extern float currentTempC;
extern bool ntcConnected;
extern float currentBatVolt;
extern int currentBatPct;
extern bool batConnected;
extern unsigned long lastSensorReadMs;

// ==========================================
// MODULE FUNCTION DECLARATIONS
// ==========================================

// sensors.cpp
int calcBatteryPercent(float v);
void updateSensors(bool immediate = false);

// faces_emojis.cpp
void drawHeart(int cx, int cy, int size);
void drawIdleFace(int frame);
void drawHappyFace(int frame);
void drawLoveFace(int frame);
void drawWinkFace(int frame);
void drawCoolFace(int frame);
void drawSleepyFace(int frame);
void drawAngryFace(int frame);
void drawSadFace(int frame);
void drawSurprisedFace(int frame);
void drawLaughingFace(int frame);
void drawConfusedFace(int frame);
void drawDizzyFace(int frame);
void drawTorchMode();
void drawStatsFace();
void drawBirthdayFace(int frame);

// faces_festive.cpp
void drawDiwaliFace(int frame);
void drawRamFace(int frame);
void drawFireworksFace(int frame);

// clock_ui.cpp
void drawSlide1_Time(int xOffset, struct tm *t);
void drawSlide2_Date(int xOffset, struct tm *t);
void drawClockFaceSlides();
void drawTimeFaceStandalone();
void drawDateFaceStandalone();

// web_server.cpp
bool isValidFace(const String &f);
String escapeJson(const String &s);
void saveSettings();
void loadSettings();
bool isOtaAuthorized();
void setupWebServer();

// main.cpp
void renderFaceByName(const String &face);
void renderCurrentFace();
void disableWiFi(bool manual = false);
