#include <Update.h>
#include <sys/time.h>
#include "app_state.h"
#include "web_ui.h"

// ==========================================
// INPUT VALIDATION & JSON ESCAPING HELPERS
// ==========================================
bool isValidFace(const String &f) {
  return (f == "idle" || f == "happy" || f == "love" || f == "wink" ||
          f == "cool" || f == "sleepy" || f == "angry" || f == "sad" ||
          f == "surprised" || f == "laughing" || f == "confused" || f == "dizzy" ||
          f == "birthday" || f == "diwali" || f == "ram" || f == "fireworks" ||
          f == "time" || f == "date" || f == "clock" || f == "stats" || f == "torch" || f == "pixel_test");
}

String escapeJson(const String &s) {
  String out;
  out.reserve(s.length() + 4);
  for (unsigned int i = 0; i < s.length(); i++) {
    char c = s.charAt(i);
    if (c == '"' || c == '\\') {
      out += '\\';
      out += c;
    } else if (c == '\n') {
      out += "\\n";
    } else if (c == '\r') {
      out += "\\r";
    } else if (c == '\t') {
      out += "\\t";
    } else if ((unsigned char)c >= 0x20) {
      out += c;
    }
  }
  return out;
}

// ==========================================
// NVS SETTINGS: Persistent Save / Load
// ==========================================
void saveSettings() {
  String pl = "";
  for (int i = 0; i < playlistCount; i++) {
    if (i > 0) pl += ",";
    pl += playlist[i].face + ":" + String(playlist[i].durationSec);
  }

  prefs.begin("mybot", false); // false = read-write
  bool changed = false;
  if (!prefs.isKey("face") || prefs.getString("face", "") != currentFace) {
    prefs.putString("face", currentFace);
    changed = true;
  }
  if (!prefs.isKey("slideshow") || prefs.getBool("slideshow", false) != slideshowActive) {
    prefs.putBool("slideshow", slideshowActive);
    changed = true;
  }
  if (!prefs.isKey("bdayName") || prefs.getString("bdayName", "") != bdayName) {
    prefs.putString("bdayName", bdayName);
    changed = true;
  }
  if (!prefs.isKey("playlist") || prefs.getString("playlist", "") != pl) {
    prefs.putString("playlist", pl);
    changed = true;
  }
  prefs.end();

  if (changed) {
    Serial.printf("[NVS] Settings saved: face=%s slideshow=%d playlist=%s\n",
                  currentFace.c_str(), slideshowActive, pl.c_str());
  }
}

void loadSettings() {
  prefs.begin("mybot", true); // true = read-only
  currentFace     = prefs.getString("face", "idle");
  slideshowActive = prefs.getBool("slideshow", false);
  bdayName        = prefs.getString("bdayName", "BUDDY");
  String pl       = prefs.getString("playlist", "");
  prefs.end();

  if (!isValidFace(currentFace)) {
    currentFace = "idle";
  }

  if (pl.length() > 0) {
    SlideItem loaded[MAX_SLIDES];
    int loadedCount = 0;
    int start = 0;
    while (start < (int)pl.length() && loadedCount < MAX_SLIDES) {
      int comma = pl.indexOf(',', start);
      String token = (comma == -1) ? pl.substring(start) : pl.substring(start, comma);
      token.trim();
      if (token.length() > 0) {
        int colon = token.indexOf(':');
        if (colon != -1) {
          String f = token.substring(0, colon);
          f.trim();
          if (isValidFace(f)) {
            int dur = token.substring(colon + 1).toInt();
            if (dur < 1) dur = 1;
            if (dur > 60) dur = 60;
            loaded[loadedCount].face = f;
            loaded[loadedCount].durationSec = dur;
            loadedCount++;
          }
        }
      }
      if (comma == -1) break;
      start = comma + 1;
    }
    if (loadedCount > 0) {
      playlistCount = loadedCount;
      for (int i = 0; i < playlistCount; i++) {
        playlist[i] = loaded[i];
      }
    }
  }

  faceStartTime = millis();
  if (slideshowActive) {
    currentSlideIndex = 0;
    slideStartTime    = faceStartTime;
    inTransition      = false;
  }
  Serial.printf("[NVS] Loaded: face=%s slideshow=%d playlistCount=%d\n",
                currentFace.c_str(), slideshowActive, playlistCount);
}

// ==========================================
// WEB SERVER HANDLERS
// ==========================================
void handleRoot() { server.send_P(200, "text/html", INDEX_HTML); }

void handleSetFace() {
  if (server.hasArg("face")) {
    String requestedFace = server.arg("face");
    requestedFace.trim();
    if (!isValidFace(requestedFace)) {
      server.send(400, "text/plain", "Invalid face parameter");
      return;
    }
    currentFace = requestedFace;
    if (server.hasArg("name")) {
      String n = server.arg("name");
      n.trim();
      if (n.length() > 10) n = n.substring(0, 10);
      if (n.length() > 0) bdayName = n;
    }
    slideshowActive = false;
    animFrame = 0;
    faceStartTime = millis();
    saveSettings();
    Serial.printf("[WEB] Emotion set to: %s (Single Mode) — Saved to NVS\n", currentFace.c_str());
    server.send(200, "text/plain", "OK: " + currentFace);
  } else {
    server.send(400, "text/plain", "Missing face parameter");
  }
}

void handleSetBday() {
  if (server.hasArg("name")) {
    String n = server.arg("name");
    n.trim();
    if (n.length() > 10) n = n.substring(0, 10);
    if (n.length() > 0) bdayName = n;
    saveSettings();
    Serial.printf("[BDAY] Name saved to NVS: %s\n", bdayName.c_str());
    server.send(200, "text/plain", "OK: " + bdayName);
  } else {
    server.send(400, "text/plain", "Missing name");
  }
}

void handleSetSlides() {
  if (server.hasArg("active")) {
    slideshowActive = (server.arg("active") == "1");
    if (slideshowActive) {
      currentSlideIndex = 0;
      slideStartTime = millis();
      faceStartTime = slideStartTime;
      inTransition = false;
    }
  }
  if (server.hasArg("items")) {
    String itemsStr = server.arg("items");
    SlideItem parsed[MAX_SLIDES];
    int parsedCount = 0;
    int start = 0;
    while (start < (int)itemsStr.length() && parsedCount < MAX_SLIDES) {
      int comma = itemsStr.indexOf(',', start);
      String token = (comma == -1) ? itemsStr.substring(start) : itemsStr.substring(start, comma);
      token.trim();
      if (token.length() > 0) {
        int colon = token.indexOf(':');
        if (colon != -1) {
          String f = token.substring(0, colon);
          f.trim();
          if (isValidFace(f)) {
            int dur = token.substring(colon + 1).toInt();
            if (dur < 1) dur = 1;
            if (dur > 60) dur = 60;
            parsed[parsedCount].face = f;
            parsed[parsedCount].durationSec = dur;
            parsedCount++;
          }
        }
      }
      if (comma == -1) break;
      start = comma + 1;
    }
    if (parsedCount > 0) {
      playlistCount = parsedCount;
      for (int i = 0; i < playlistCount; i++) {
        playlist[i] = parsed[i];
      }
      currentSlideIndex = 0;
      slideStartTime = millis();
      faceStartTime = slideStartTime;
      inTransition = false;
      Serial.printf("[SLIDESHOW] Loaded %d slides. Active: %d\n", playlistCount, slideshowActive);
    } else {
      Serial.println("[SLIDESHOW] No valid slides parsed; keeping previous playlist.");
    }
  }
  saveSettings();
  server.send(200, "text/plain", "OK: Slides Updated & Saved");
}

void handleGetSlides() {
  String json = "{\"active\":";
  json += (slideshowActive ? "true" : "false");
  json += ",\"currentFace\":\"" + escapeJson(currentFace) + "\"";
  json += ",\"bdayName\":\"" + escapeJson(bdayName) + "\"";
  json += ",\"slides\":[";
  for (int i = 0; i < playlistCount; i++) {
    if (i > 0) json += ",";
    json += "{\"face\":\"" + escapeJson(playlist[i].face) + "\",\"duration\":" + String(playlist[i].durationSec) + "}";
  }
  json += "]}";
  server.send(200, "application/json", json);
}

void handleGetStats() {
  char buf[160];
  snprintf(buf, sizeof(buf),
           "{\"tempC\":%.1f,\"ntcOk\":%s,\"batPct\":%d,\"batVolt\":%.2f,\"batOk\":%s}",
           currentTempC, (ntcConnected ? "true" : "false"),
           currentBatPct, currentBatVolt, (batConnected ? "true" : "false"));
  server.send(200, "application/json", buf);
}

void handleSyncTime() {
  if (server.hasArg("epoch")) {
    time_t epoch = (time_t)strtoll(server.arg("epoch").c_str(), nullptr, 10);
    long tzOffsetSec = 0;
    if (server.hasArg("tz")) {
      tzOffsetSec = server.arg("tz").toInt() * 60L;
    }
    struct timeval tv;
    tv.tv_sec = epoch + tzOffsetSec;
    tv.tv_usec = 0;
    settimeofday(&tv, NULL);
    timeSynced = true;
    Serial.printf("[TIME] Synced with user device! Epoch: %ld, TZ: %ld sec\n", (long)epoch, tzOffsetSec);
    server.send(200, "text/plain", "OK: Time Synced");
  } else {
    server.send(400, "text/plain", "Missing epoch parameter");
  }
}

bool isOtaAuthorized() {
  if (server.hasHeader("X-OTA-Pass") && server.header("X-OTA-Pass") == OTA_PASS) return true;
  if (server.hasArg("pass") && server.arg("pass") == OTA_PASS) return true;
  return false;
}

void setupWebServer() {
  const char *headerKeys[] = {"X-OTA-Pass"};
  server.collectHeaders(headerKeys, 1);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/set", HTTP_GET, handleSetFace);
  server.on("/setslides", HTTP_GET, handleSetSlides);
  server.on("/getslides", HTTP_GET, handleGetSlides);
  server.on("/getstats", HTTP_GET, handleGetStats);
  server.on("/synctime", HTTP_GET, handleSyncTime);
  server.on("/setbday", HTTP_GET, handleSetBday);
  server.on("/getbday", HTTP_GET, []() {
    server.send(200, "text/plain", bdayName);
  });
  server.on("/sleep", HTTP_GET, []() {
    server.send(200, "text/plain", "OK: Turning off WiFi to save battery");
    delay(200);
    disableWiFi(true);
  });

  // Protected Web Browser OTA Route (Requires OTA_PASS via X-OTA-Pass header or ?pass= arg)
  static bool webOtaAuth = false;
  static bool webOtaBegun = false;
  server.on("/update", HTTP_POST, []() {
    if (!isOtaAuthorized() || !webOtaAuth) {
      webOtaAuth = false;
      webOtaBegun = false;
      server.sendHeader("Connection", "close");
      server.send(401, "text/plain", "Unauthorized: Invalid OTA password");
      return;
    }
    bool ok = webOtaBegun && !Update.hasError();
    webOtaAuth = false;
    webOtaBegun = false;
    server.sendHeader("Connection", "close");
    server.send(ok ? 200 : 500, "text/plain", ok ? "OK" : "FAIL");
    if (ok) {
      delay(500);
      ESP.restart();
    }
  }, []() {
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
      webOtaAuth = isOtaAuthorized();
      webOtaBegun = false;
      if (!webOtaAuth) {
        Serial.println("[WEB OTA] Rejected unauthorized upload attempt!");
        return;
      }
      Serial.printf("[WEB OTA] Starting update: %s\n", upload.filename.c_str());
      if (oledConnected) {
        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE);
        display.setTextSize(1);
        display.setCursor(14, 20);
        display.println("WEB OTA FLASHING");
        display.setCursor(20, 36);
        display.println("Please Wait...");
        display.display();
      }
      webOtaBegun = Update.begin(UPDATE_SIZE_UNKNOWN);
      if (!webOtaBegun) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (webOtaAuth && webOtaBegun) {
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
          Update.printError(Serial);
        }
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (webOtaAuth && webOtaBegun) {
        if (Update.end(true)) {
          Serial.printf("[WEB OTA] Flash Success: %u bytes\n", upload.totalSize);
          if (oledConnected) {
            display.clearDisplay();
            display.setCursor(18, 24);
            display.println("UPDATE SUCCESS!");
            display.setCursor(26, 40);
            display.println("REBOOTING...");
            display.display();
          }
        } else {
          Update.printError(Serial);
        }
      }
    } else if (upload.status == UPLOAD_FILE_ABORTED) {
      if (webOtaAuth && webOtaBegun) {
        Update.abort();
      }
      webOtaAuth = false;
      webOtaBegun = false;
    }
  });

  server.onNotFound([]() {
    server.sendHeader("Location", "http://192.168.4.1/", true);
    server.send(302, "text/plain", "");
  });
  server.begin();
  Serial.println("[SERVER] Web Server started on port 80 with Web OTA!");
}
