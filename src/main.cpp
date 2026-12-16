#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <Update.h>
#include <Wire.h>
#include "esp_wifi.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include "app_state.h"

// ==========================================
// GLOBAL OBJECTS & SHARED STATE
// ==========================================
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
WebServer server(80);
DNSServer dnsServer;
Preferences prefs;

const GFXfont *FONT_BOLD_9PT  = &FreeSansBold9pt7b;
const GFXfont *FONT_BOLD_24PT = &FreeSansBold24pt7b;

const char *AP_SSID  = AP_SSID_STR;
const char *AP_PASS  = AP_PASS_STR;
const char *OTA_PASS = OTA_PASS_STR;

String currentFace = "idle";
String bdayName    = "BUDDY";
unsigned long lastAnimUpdate = 0;
unsigned long bootTime       = 0;
unsigned long faceStartTime  = 0;
int animFrame                = 0;
bool oledConnected           = false;

bool wifiEnabled            = true;
unsigned long wifiOffTime   = 60000;
bool timeSynced             = false;

SlideItem playlist[MAX_SLIDES] = {
  {"time", 4},
  {"date", 3},
  {"happy", 4},
  {"cool", 3}
};
int playlistCount                = 4;
bool slideshowActive             = false;
int currentSlideIndex            = 0;
unsigned long slideStartTime     = 0;
bool inTransition                = false;
unsigned long transitionStartTime = 0;
int transitionFromIndex          = 0;
int transitionToIndex            = 0;
uint8_t slideBufA[1024];
uint8_t slideBufB[1024];

float currentTempC             = 0.0f;
bool ntcConnected              = false;
float currentBatVolt           = 0.0f;
int currentBatPct              = 0;
bool batConnected              = false;
unsigned long lastSensorReadMs = 0;

// ==========================================
// DISPLAY ROUTER & SLIDESHOW ENGINE
// ==========================================
void renderFaceByName(const String &face) {
  if (face == "idle") {
    drawIdleFace(animFrame);
  } else if (face == "happy") {
    drawHappyFace(animFrame);
  } else if (face == "love") {
    drawLoveFace(animFrame);
  } else if (face == "wink") {
    drawWinkFace(animFrame);
  } else if (face == "cool") {
    drawCoolFace(animFrame);
  } else if (face == "sleepy") {
    drawSleepyFace(animFrame);
  } else if (face == "angry") {
    drawAngryFace(animFrame);
  } else if (face == "sad") {
    drawSadFace(animFrame);
  } else if (face == "surprised") {
    drawSurprisedFace(animFrame);
  } else if (face == "laughing") {
    drawLaughingFace(animFrame);
  } else if (face == "confused") {
    drawConfusedFace(animFrame);
  } else if (face == "dizzy") {
    drawDizzyFace(animFrame);
  } else if (face == "birthday") {
    drawBirthdayFace(animFrame);
  } else if (face == "diwali") {
    drawDiwaliFace(animFrame);
  } else if (face == "ram") {
    drawRamFace(animFrame);
  } else if (face == "fireworks") {
    drawFireworksFace(animFrame);
  } else if (face == "time") {
    drawTimeFaceStandalone();
  } else if (face == "date") {
    drawDateFaceStandalone();
  } else if (face == "clock") {
    drawClockFaceSlides();
  } else if (face == "stats") {
    drawStatsFace();
  } else if (face == "torch" || face == "pixel_test") {
    drawTorchMode();
  } else {
    drawIdleFace(animFrame);
  }
}

void renderSlideTransition(int shift) {
  uint8_t *screen = display.getBuffer();
  for (int page = 0; page < 8; page++) {
    int pageOffset = page * 128;
    for (int x = 0; x < 128; x++) {
      int srcA_x = x + shift;
      if (srcA_x >= 0 && srcA_x < 128) {
        screen[pageOffset + x] = slideBufA[pageOffset + srcA_x];
      } else {
        int srcB_x = x - (128 - shift);
        if (srcB_x >= 0 && srcB_x < 128) {
          screen[pageOffset + x] = slideBufB[pageOffset + srcB_x];
        } else {
          screen[pageOffset + x] = 0;
        }
      }
    }
  }
}

void handleSlideshow() {
  if (playlistCount == 0) {
    renderFaceByName(currentFace);
    return;
  }

  unsigned long now = millis();

  if (inTransition) {
    unsigned long elapsed = now - transitionStartTime;
    if (elapsed >= TRANSITION_DURATION_MS) {
      inTransition = false;
      currentSlideIndex = transitionToIndex;
      slideStartTime = now;
      faceStartTime = now;
      renderFaceByName(playlist[currentSlideIndex].face);
    } else {
      float p = (float)elapsed / (float)TRANSITION_DURATION_MS;
      float ease = p * p * (3.0f - 2.0f * p);
      int shift = (int)(ease * 128.0f);
      renderSlideTransition(shift);
    }
  } else {
    unsigned long duration = (unsigned long)playlist[currentSlideIndex].durationSec * 1000UL;
    if (now - slideStartTime >= duration) {
      if (playlistCount > 1) {
        transitionFromIndex = currentSlideIndex;
        transitionToIndex = (currentSlideIndex + 1) % playlistCount;

        renderFaceByName(playlist[transitionFromIndex].face);
        memcpy(slideBufA, display.getBuffer(), 1024);

        faceStartTime = now;
        renderFaceByName(playlist[transitionToIndex].face);
        memcpy(slideBufB, display.getBuffer(), 1024);

        inTransition = true;
        transitionStartTime = now;
        renderSlideTransition(0);
      } else {
        slideStartTime = now;
        faceStartTime = now;
        renderFaceByName(playlist[currentSlideIndex].face);
      }
    } else {
      renderFaceByName(playlist[currentSlideIndex].face);
    }
  }
}

void renderCurrentFace() {
  if (slideshowActive) {
    handleSlideshow();
  } else {
    renderFaceByName(currentFace);
  }

  // Top-right Wi-Fi status dot (suppressed on clean faces in both single & slideshow modes)
  const String &activeFace = (slideshowActive && playlistCount > 0) ? playlist[currentSlideIndex].face : currentFace;
  if (wifiEnabled && !inTransition &&
      activeFace != "time" && activeFace != "date" && activeFace != "clock" &&
      activeFace != "ram" && activeFace != "diwali" && activeFace != "birthday" &&
      activeFace != "torch" && activeFace != "pixel_test") {
    if (WiFi.softAPgetStationNum() > 0) {
      display.fillCircle(124, 4, 2, SSD1306_WHITE);
    } else if ((animFrame % 4) < 2) {
      display.fillCircle(124, 4, 2, SSD1306_WHITE);
    }
  }

  display.display();
}

// ==========================================
// WI-FI BATTERY SAVER & ARDUINO OTA
// ==========================================
void disableWiFi(bool manual) {
  if (!wifiEnabled) return;
  wifiEnabled = false;

  Serial.println("\n==========================================");
  if (manual) {
    Serial.println("[BATTERY SAVER] Manual Wi-Fi shutdown requested by user.");
    Serial.println("[BATTERY SAVER] Turning OFF Wi-Fi (Turned Off by User)...");
  } else {
    Serial.println("[BATTERY SAVER] EXACT 1 MINUTE REACHED!");
    Serial.println("[BATTERY SAVER] Turning OFF Wi-Fi (No Device Connected)...");
  }
  Serial.println("==========================================");

  dnsServer.stop();
  server.stop();
  ArduinoOTA.end();

  WiFi.softAPdisconnect(true);
  WiFi.disconnect(true);
  WiFi.enableAP(false);
  WiFi.mode(WIFI_OFF);
  esp_wifi_stop();

  setCpuFrequencyMhz(80);
  digitalWrite(STATUS_LED, HIGH);

  if (oledConnected) {
    display.clearDisplay();
    display.drawRoundRect(4, 6, 120, 52, 6, SSD1306_WHITE);
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(38, 14);
    display.println("WIFI OFF");
    display.setCursor(8, 28);
    display.println(manual ? "Turned Off by User" : "No Device Connected");
    display.setCursor(18, 42);
    display.println("Battery Mode ON");
    display.display();
    delay(2000);
  }

  Serial.println("[BATTERY SAVER] Wi-Fi is now completely OFF (CPU @ 80MHz).");
  Serial.println("[BATTERY SAVER] To reconnect, power OFF and ON (restart) device.\n");
}

static void setupArduinoOTA() {
  ArduinoOTA.setHostname("mybot");
  ArduinoOTA.setPassword(OTA_PASS);
  ArduinoOTA.onStart([]() {
    Serial.println("[ARDUINO OTA] Start wireless flash...");
    if (oledConnected) {
      display.clearDisplay();
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(18, 14);
      display.println("OTA FLASHING");
      display.display();
    }
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    int pct = (total > 0) ? (int)((progress * 100ULL) / total) : 0;
    if (oledConnected) {
      display.clearDisplay();
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(16, 12);
      display.println("OTA WIRELESS");
      display.drawRect(14, 28, 100, 12, SSD1306_WHITE);
      display.fillRect(16, 30, (pct * 96) / 100, 8, SSD1306_WHITE);
      display.setCursor(52, 46);
      display.printf("%d%%", pct);
      display.display();
    }
  });
  ArduinoOTA.onEnd([]() {
    Serial.println("[ARDUINO OTA] Done!");
    if (oledConnected) {
      display.clearDisplay();
      display.setCursor(18, 24);
      display.println("UPDATE SUCCESS!");
      display.setCursor(26, 40);
      display.println("REBOOTING...");
      display.display();
    }
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("[ARDUINO OTA] Error: %u\n", error);
  });
  ArduinoOTA.begin();
  Serial.println("[OTA] ArduinoOTA service active on port 3232!");
}

// ==========================================
// SETUP & LOOP
// ==========================================
void setup() {
#if DISABLE_BROWNOUT
  // Optional: Disable hardware brownout detector only when running on unstable rails without bulk decoupling cap
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
#endif

  Serial.begin(115200);
  delay(1000);
  Serial.println("\n==========================================");
  Serial.println("  MY BOT - ESP32-C3 SuperMini Stable AP   ");
  Serial.println("==========================================");

  loadSettings();

  // Initialize ADC for 10k NTC & Battery VDR
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  updateSensors(true);
  lastSensorReadMs = millis();
  Serial.printf("[SENSORS] Init -> Temp: %.1fC (ok=%d) | Bat: %d%% %.2fV (ok=%d)\n",
                currentTempC, ntcConnected, currentBatPct, currentBatVolt, batConnected);

  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(STATUS_LED, LOW); // LOW = ON on SuperMini

  // 1. Clean Wi-Fi reset & start SoftAP
  WiFi.softAPdisconnect(true);
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  delay(100);

  WiFi.mode(WIFI_AP);
  delay(50);
  bool apStarted = WiFi.softAP(AP_SSID, AP_PASS);
  delay(50);

  // Limit TX power to 8.5 dBm to protect SuperMini's onboard LDO from peak current brownouts
  esp_wifi_set_max_tx_power(34);
  Serial.println("[RF POWER] TX Power set to 8.5 dBm (SuperMini Stable Mode)");

  if (apStarted) {
    IPAddress IP = WiFi.softAPIP();
    Serial.println("[WIFI AP BROADCASTING]");
    Serial.printf("SSID: '%s'\n", AP_SSID);
    Serial.printf("Password: '%s'\n", AP_PASS);
    Serial.print("IP Address: ");
    Serial.println(IP);
  } else {
    Serial.println("[ERROR] Failed to start SoftAP!");
  }

  // 2. Captive Portal, Web Server & OTA
  dnsServer.start(DNS_PORT_NUM, "*", WiFi.softAPIP());
  setupWebServer();
  setupArduinoOTA();

  // 3. Initialize I2C OLED (400kHz Fast Mode)
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);
  Wire.setTimeOut(30);

  Wire.beginTransmission(SCREEN_ADDRESS);
  if (Wire.endTransmission() == 0) {
    if (display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
      oledConnected = true;
      Serial.println("[OLED] Display connected at 0x3C!");
    }
  } else {
    Wire.beginTransmission(0x3D);
    if (Wire.endTransmission() == 0) {
      if (display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
        oledConnected = true;
        Serial.println("[OLED] Display connected at 0x3D!");
      }
    }
  }

  if (oledConnected) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(18, 12);
    display.println("MY BOT READY!");
    display.setCursor(10, 26);
    display.println("WiFi: my bot");
    display.setCursor(10, 38);
    display.println("IP: 192.168.4.1");
    display.setCursor(10, 50);
    display.println("Auto-Off: 1m idle");
    display.display();
  }

  bootTime = millis();
  lastAnimUpdate = bootTime;
  faceStartTime = bootTime;

  Serial.println("[READY] Broadcast active. Search for 'my bot' on your phone!");
  Serial.println("[BATTERY SAVER] Wi-Fi turns OFF after 1 min ONLY IF NO DEVICE CONNECTS.");
  Serial.println("[BATTERY SAVER] If anyone is connected or uploading code, Wi-Fi STAYS ON!");
}

void loop() {
  unsigned long now = millis();

  // 1. Periodic background sensor sampling (every 500ms)
  if (now - lastSensorReadMs >= SENSOR_READ_INTERVAL_MS) {
    lastSensorReadMs = now;
    updateSensors(false);
  }

  // 2. Wi-Fi & Services (Auto-Off only if no client connected)
  if (wifiEnabled) {
    ArduinoOTA.handle();
    dnsServer.processNextRequest();
    server.handleClient();

    int stations = WiFi.softAPgetStationNum();
    if (stations > 0 || Update.isRunning()) {
      wifiOffTime = now + 60000;
    } else if ((long)(now - wifiOffTime) >= 0) {
      disableWiFi(false);
    } else {
      static unsigned long lastLog = 0;
      if (now - lastLog >= 3000) {
        lastLog = now;
        long rem = (long)(wifiOffTime - now);
        unsigned long secLeft = (rem > 0) ? ((unsigned long)rem / 1000UL) : 0;
        Serial.printf("[WIFI ACTIVE] Stations: %d | Auto-off in: %luds (if no connection)\n",
                      stations, secLeft);
      }
    }
  }

  // 3. OLED Animation Update (After 1.5s boot splash hold)
  if (now - bootTime >= 1500) {
    static unsigned long lastFaceFrame = 0;
    if (now - lastFaceFrame >= FACE_FRAME_MS) {
      lastFaceFrame = now;
      animFrame++;
    }

    if (now - lastAnimUpdate >= ANIM_INTERVAL_MS) {
      lastAnimUpdate = now;
      if (oledConnected) {
        renderCurrentFace();
      }
    }
  }

  delay(5);
}
