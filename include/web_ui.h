#pragma once
#include <pgmspace.h>

// ==========================================
// WEB DASHBOARD INTERFACE (HTML + CSS + JS)
// Stored in Flash PROGMEM so single-binary OTA updates the UI seamlessly.
// ==========================================
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>MY BOT - OLED Emotion Controller</title>
  <style>
    :root {
      --bg: #090d16;
      --card-bg: rgba(255, 255, 255, 0.05);
      --card-border: rgba(255, 255, 255, 0.1);
      --accent: #6366f1;
      --accent-glow: rgba(99, 102, 241, 0.4);
      --cyan: #06b6d4;
      --pink: #ec4899;
      --text: #f8fafc;
      --text-dim: #94a3b8;
    }
    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
      -webkit-tap-highlight-color: transparent;
    }
    body {
      background: var(--bg);
      background-image:
        radial-gradient(at 0% 0%, rgba(99, 102, 241, 0.18) 0px, transparent 50%),
        radial-gradient(at 100% 100%, rgba(236, 72, 153, 0.15) 0px, transparent 50%);
      color: var(--text);
      min-height: 100vh;
      padding: 18px 14px 40px;
    }
    header {
      text-align: center;
      margin-bottom: 22px;
    }
    .badge {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      background: rgba(99, 102, 241, 0.15);
      border: 1px solid rgba(99, 102, 241, 0.35);
      color: #a5b4fc;
      padding: 4px 12px;
      border-radius: 999px;
      font-size: 11px;
      font-weight: 600;
      letter-spacing: 0.5px;
      margin-bottom: 8px;
    }
    .pulse-dot {
      width: 7px;
      height: 7px;
      background: #10b981;
      border-radius: 50%;
      box-shadow: 0 0 8px #10b981;
      animation: pulse 1.5s infinite;
    }
    @keyframes pulse {
      0%, 100% { opacity: 1; transform: scale(1); }
      50% { opacity: 0.4; transform: scale(0.85); }
    }
    h1 {
      font-size: 26px;
      font-weight: 800;
      background: linear-gradient(135deg, #fff 30%, #a5b4fc 100%);
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
      margin-bottom: 4px;
    }
    .subtitle {
      color: var(--text-dim);
      font-size: 13px;
    }
    .active-bar {
      background: rgba(15, 23, 42, 0.7);
      border: 1px solid var(--card-border);
      backdrop-filter: blur(10px);
      border-radius: 14px;
      padding: 12px 16px;
      margin-bottom: 14px;
      max-width: 500px;
      margin-left: auto;
      margin-right: auto;
      display: flex;
      justify-content: space-between;
      align-items: center;
    }
    .active-bar span {
      font-size: 12px;
      color: var(--text-dim);
    }
    .active-pill {
      font-size: 13px;
      font-weight: 700;
      color: #38bdf8;
      text-transform: uppercase;
      letter-spacing: 0.5px;
    }
    .telemetry-bar {
      display: flex;
      justify-content: center;
      gap: 10px;
      margin-bottom: 16px;
      flex-wrap: wrap;
    }
    .telemetry-chip {
      background: rgba(15, 23, 42, 0.78);
      border-radius: 20px;
      padding: 6px 14px;
      font-size: 12px;
      font-weight: 700;
      display: flex;
      align-items: center;
      gap: 6px;
    }
    .grid {
      display: grid;
      grid-template-columns: repeat(2, 1fr);
      gap: 12px;
      max-width: 500px;
      margin: 0 auto;
    }
    @media (min-width: 480px) {
      .grid {
        grid-template-columns: repeat(3, 1fr);
      }
    }
    .card {
      background: var(--card-bg);
      border: 1px solid var(--card-border);
      backdrop-filter: blur(12px);
      border-radius: 16px;
      padding: 16px 12px;
      text-align: center;
      cursor: pointer;
      transition: all 0.2s cubic-bezier(0.4, 0, 0.2, 1);
      position: relative;
      overflow: hidden;
      user-select: none;
    }
    .card:active {
      transform: scale(0.95);
    }
    .card.selected {
      background: linear-gradient(135deg, rgba(99, 102, 241, 0.25), rgba(236, 72, 153, 0.2));
      border-color: #818cf8;
      box-shadow: 0 0 20px var(--accent-glow);
    }
    .card.selected::before {
      content: "";
      position: absolute;
      top: 6px;
      right: 6px;
      width: 8px;
      height: 8px;
      background: #38bdf8;
      border-radius: 50%;
      box-shadow: 0 0 6px #38bdf8;
    }
    .emoji {
      font-size: 34px;
      display: block;
      margin-bottom: 8px;
      transition: transform 0.25s ease;
    }
    .card:hover .emoji {
      transform: scale(1.15);
    }
    .title {
      font-size: 14px;
      font-weight: 700;
      color: var(--text);
      margin-bottom: 2px;
    }
    .desc {
      font-size: 11px;
      color: var(--text-dim);
    }
    .test-card {
      grid-column: 1 / -1;
      background: linear-gradient(135deg, rgba(16, 185, 129, 0.15), rgba(6, 182, 212, 0.15));
      border-color: rgba(16, 185, 129, 0.35);
      margin-top: 6px;
      display: flex;
      align-items: center;
      justify-content: center;
      gap: 14px;
      padding: 14px 18px;
      text-align: left;
    }
    .test-card.selected {
      border-color: #34d399;
      box-shadow: 0 0 20px rgba(52, 211, 153, 0.4);
    }
    .test-card .emoji {
      margin: 0;
      font-size: 28px;
    }
    .studio-card {
      background: rgba(15, 23, 42, 0.75);
      border: 1px solid rgba(99, 102, 241, 0.35);
      backdrop-filter: blur(14px);
      border-radius: 16px;
      padding: 16px 14px;
      margin-bottom: 20px;
      max-width: 500px;
      margin-left: auto;
      margin-right: auto;
      box-shadow: 0 4px 20px rgba(0, 0, 0, 0.25);
    }
    .studio-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 12px;
      gap: 8px;
    }
    .slide-item {
      background: rgba(255, 255, 255, 0.04);
      border: 1px solid rgba(255, 255, 255, 0.08);
      border-radius: 12px;
      padding: 8px 10px;
      margin-bottom: 8px;
      display: flex;
      align-items: center;
      gap: 6px;
      transition: background 0.2s;
    }
    .slide-item.dragging {
      opacity: 0.5;
      border: 1px dashed #818cf8;
    }
    .slide-select {
      background: #0b1120;
      color: #f8fafc;
      border: 1px solid rgba(255, 255, 255, 0.15);
      border-radius: 8px;
      padding: 6px 8px;
      font-size: 12px;
      flex: 1;
      min-width: 0;
      outline: none;
    }
    .dur-ctrl {
      display: flex;
      align-items: center;
      gap: 3px;
      background: rgba(0, 0, 0, 0.3);
      border: 1px solid rgba(255, 255, 255, 0.1);
      border-radius: 8px;
      padding: 2px 4px;
    }
    .step-btn {
      background: rgba(255, 255, 255, 0.12);
      color: #fff;
      border: none;
      border-radius: 6px;
      width: 24px;
      height: 24px;
      display: flex;
      align-items: center;
      justify-content: center;
      cursor: pointer;
      font-weight: 700;
      font-size: 13px;
    }
    .step-btn:active { transform: scale(0.9); }
    .dur-val {
      font-size: 12px;
      font-weight: 700;
      color: #38bdf8;
      min-width: 24px;
      text-align: center;
    }
    .del-btn {
      background: rgba(239, 68, 68, 0.15);
      color: #f87171;
      border: 1px solid rgba(239, 68, 68, 0.3);
      border-radius: 6px;
      width: 26px;
      height: 26px;
      display: flex;
      align-items: center;
      justify-content: center;
      cursor: pointer;
      font-size: 12px;
    }
    .reorder-col {
      display: flex;
      flex-direction: column;
      gap: 2px;
    }
    .reorder-btn {
      background: transparent;
      color: #64748b;
      border: none;
      cursor: pointer;
      font-size: 10px;
      line-height: 1;
      padding: 1px;
    }
    .reorder-btn:hover { color: #a5b4fc; }
    footer {
      text-align: center;
      margin-top: 24px;
      font-size: 11px;
      color: var(--text-dim);
    }
  </style>
</head>
<body>

  <header>
    <div class="badge">
      <div class="pulse-dot"></div>
      WIFI AP: "my bot" (Auto-Off: 60s)
    </div>
    <h1>MY BOT OLED</h1>
    <p class="subtitle">Tap any emotion to project it live on OLED</p>
    <div style="display:flex; gap:8px; justify-content:center; margin-top:8px; flex-wrap:wrap;">
      <button id="syncBtn" onclick="syncTimeWithDevice()" style="background: rgba(99, 102, 241, 0.2); border: 1px solid rgba(99, 102, 241, 0.4); color: #a5b4fc; padding: 6px 14px; border-radius: 20px; font-size: 11px; font-weight: 600; cursor: pointer; transition: all 0.2s;">
        🕒 Sync Phone Time
      </button>
      <button onclick="if(confirm('Turn off Wi-Fi now to save battery?')){fetch('/sleep');alert('Wi-Fi is turning OFF! Device will now run in low-power battery mode.');}" style="background: rgba(16, 185, 129, 0.15); border: 1px solid rgba(16, 185, 129, 0.4); color: #34d399; padding: 6px 14px; border-radius: 20px; font-size: 11px; font-weight: 600; cursor: pointer;">
        🔋 Turn Off Wi-Fi Now (Save ~85% Battery)
      </button>
    </div>
  </header>

  <div class="active-bar">
    <span>CURRENT MOOD:</span>
    <span class="active-pill" id="currentLabel">SINGLE (NORMAL)</span>
  </div>

  <!-- Live Telemetry Bar (10k NTC Temp & Battery VDR) -->
  <div class="telemetry-bar">
    <div class="telemetry-chip" style="border:1px solid rgba(56, 189, 248, 0.35);">
      <span>🌡️</span>
      <span style="color:var(--text-dim);">Temp:</span>
      <span id="liveTemp" style="color:#38bdf8;">--.- °C</span>
    </div>
    <div class="telemetry-chip" style="border:1px solid rgba(52, 211, 153, 0.35);">
      <span>🔋</span>
      <span style="color:var(--text-dim);">Battery:</span>
      <span id="liveBat" style="color:#34d399;">--% (--.--V)</span>
    </div>
  </div>

  <!-- Slideshow Playlist Studio -->
  <div class="studio-card">
    <div class="studio-header">
      <div>
        <div style="font-weight:700; font-size:14px; color:#38bdf8; display:flex; align-items:center; gap:6px;">
          <span>🎞️</span> Slideshow Playlist
          <span id="slideSavedBadge" style="font-size:11px; color:#34d399; font-weight:700; margin-left:4px;"></span>
        </div>
        <div style="font-size:11px; color:var(--text-dim);">Automated carousel with custom durations (auto-saved to memory)</div>
      </div>
      <button id="slideshowToggleBtn" onclick="toggleSlideshow()" style="background:linear-gradient(135deg, #10b981, #06b6d4); color:#fff; border:none; padding:7px 14px; border-radius:20px; font-size:12px; font-weight:700; cursor:pointer; box-shadow:0 0 12px rgba(16,185,129,0.3);">
        ▶ Start Slideshow
      </button>
    </div>

    <div id="playlistList"></div>

    <div style="display:flex; gap:8px; margin-top:8px;">
      <button onclick="addSlideItem()" style="flex:1; background:rgba(99, 102, 241, 0.15); border:1px dashed #818cf8; color:#a5b4fc; padding:8px; border-radius:10px; font-size:12px; font-weight:600; cursor:pointer;">
        ➕ Add Slide (+)
      </button>
    </div>
  </div>

  <div class="grid">
    <div class="card" id="card_time" onclick="setFace('time', 'Digital Time (Live)', this)">
      <span class="emoji">🕒</span>
      <div class="title">Digital Time</div>
      <div class="desc">HH : MM : SS Live</div>
    </div>

    <div class="card" id="card_date" onclick="setFace('date', 'Today Date', this)">
      <span class="emoji">📅</span>
      <div class="title">Today Date</div>
      <div class="desc">Day, Month, Year</div>
    </div>

    <div class="card" id="card_clock" onclick="setFace('clock', 'Smart Clock (Auto)', this)">
      <span class="emoji">⏰</span>
      <div class="title">Smart Clock</div>
      <div class="desc">Auto Time & Date</div>
    </div>

    <div class="card" id="card_stats" onclick="setFace('stats', 'Temp & Battery 🌡️', this)">
      <span class="emoji">🌡️</span>
      <div class="title">Temp & Battery</div>
      <div class="desc">Live °C & Battery %</div>
    </div>

    <div class="card" id="card_idle" onclick="setFace('idle', 'Normal / Blink', this)">
      <span class="emoji">👀</span>
      <div class="title">Normal</div>
      <div class="desc">Cute Blinking</div>
    </div>

    <div class="card" id="card_happy" onclick="setFace('happy', 'Happy / Smile', this)">
      <span class="emoji">😊</span>
      <div class="title">Happy</div>
      <div class="desc">Big Joyful Smile</div>
    </div>

    <div class="card" id="card_love" onclick="setFace('love', 'Love / Heart Eyes', this)">
      <span class="emoji">😍</span>
      <div class="title">Love</div>
      <div class="desc">Pulsing Hearts</div>
    </div>

    <div class="card" id="card_wink" onclick="setFace('wink', 'Wink / Naughty', this)">
      <span class="emoji">😉</span>
      <div class="title">Wink</div>
      <div class="desc">Playful Wink</div>
    </div>

    <div class="card" id="card_cool" onclick="setFace('cool', 'Cool / Sunglasses', this)">
      <span class="emoji">😎</span>
      <div class="title">Cool</div>
      <div class="desc">Dark Shades</div>
    </div>

    <div class="card" id="card_sleepy" onclick="setFace('sleepy', 'Sleepy / Zzz', this)">
      <span class="emoji">😴</span>
      <div class="title">Sleepy</div>
      <div class="desc">Sleeping Zzz</div>
    </div>

    <div class="card" id="card_angry" onclick="setFace('angry', 'Angry / Grr', this)">
      <span class="emoji">😡</span>
      <div class="title">Angry</div>
      <div class="desc">Fierce Eyes</div>
    </div>

    <div class="card" id="card_sad" onclick="setFace('sad', 'Sad / Tearful', this)">
      <span class="emoji">😢</span>
      <div class="title">Sad</div>
      <div class="desc">Droopy Tear</div>
    </div>

    <div class="card" id="card_surprised" onclick="setFace('surprised', 'Shocked / Wow', this)">
      <span class="emoji">😲</span>
      <div class="title">Shocked</div>
      <div class="desc">Huge Eyes</div>
    </div>

    <div class="card" id="card_laughing" onclick="setFace('laughing', 'Laughing / XD', this)">
      <span class="emoji">😆</span>
      <div class="title">Laughing</div>
      <div class="desc">XD Giggle</div>
    </div>

    <div class="card" id="card_confused" onclick="setFace('confused', 'Confused / Thinking', this)">
      <span class="emoji">🤨</span>
      <div class="title">Confused</div>
      <div class="desc">Raised Eyebrow</div>
    </div>

    <div class="card" id="card_dizzy" onclick="setFace('dizzy', 'Dizzy / Knockout', this)">
      <span class="emoji">😵</span>
      <div class="title">Dizzy</div>
      <div class="desc">XX Knockout</div>
    </div>

    <div class="card" id="card_birthday" onclick="selectBirthday(this)" style="grid-column: 1 / -1; background: linear-gradient(135deg, rgba(255,215,0,0.18), rgba(236,72,153,0.22)); border-color: rgba(255,215,0,0.45); padding: 12px 14px;">
      <div style="display:flex; align-items:center; justify-content:space-between; flex-wrap:wrap; gap:8px;">
        <div style="display:flex; align-items:center; gap:8px;">
          <span class="emoji" style="margin:0; font-size:30px;">🎂</span>
          <div style="text-align:left;">
            <div class="title" style="color:#fbbf24; font-size:14px;">Happy Birthday</div>
            <div class="desc">Screen 1: HAPPY • 2: BIRTHDAY • 3: Name • 4: Cake</div>
          </div>
        </div>
        <div style="display:flex; align-items:center; gap:6px;" onclick="event.stopPropagation()">
          <input type="text" id="bdayInput" maxlength="10" placeholder="NAME" value="BUDDY"
                 style="background:rgba(9, 13, 22, 0.85); border:1px solid #fbbf24; color:#f8fafc; border-radius:8px; padding:6px 8px; font-size:13px; font-weight:800; width:110px; text-align:center; text-transform:uppercase; outline:none;">
          <button onclick="saveAndPlayBday()" style="background:linear-gradient(135deg, #fbbf24, #f43f5e); border:none; border-radius:8px; color:#fff; font-weight:700; padding:7px 12px; font-size:12px; cursor:pointer; box-shadow:0 0 10px rgba(251,191,36,0.3);">
            Play 🎂
          </button>
        </div>
      </div>
    </div>

    <div class="card" id="card_diwali" onclick="setFace('diwali', 'Diwali 🪔', this)" style="background: linear-gradient(135deg, rgba(255,165,0,0.2), rgba(255,215,0,0.15)); border-color: rgba(255,165,0,0.4);">
      <span class="emoji">🪔</span>
      <div class="title" style="color:#fbbf24;">Diwali</div>
      <div class="desc">Diya & Rangoli</div>
    </div>

    <div class="card" id="card_ram" onclick="setFace('ram', 'Jai Shri Ram 🏹', this)" style="background: linear-gradient(135deg, rgba(255,140,0,0.2), rgba(255,69,0,0.15)); border-color: rgba(255,140,0,0.4);">
      <span class="emoji">🏹</span>
      <div class="title" style="color:#fb923c;">Ram Ji</div>
      <div class="desc">Jai Shri Ram</div>
    </div>

    <div class="card" id="card_fireworks" onclick="setFace('fireworks', 'Fireworks 🎆', this)" style="background: linear-gradient(135deg, rgba(239,68,68,0.2), rgba(245,158,11,0.15)); border-color: rgba(239,68,68,0.4);">
      <span class="emoji">🎆</span>
      <div class="title" style="color:#f87171;">Patake</div>
      <div class="desc">Skyshot & Fireworks</div>
    </div>

    <div class="card test-card" id="card_torch" onclick="setFace('torch', 'Torch (Full Light) 🔦', this)" style="background: linear-gradient(135deg, rgba(254, 240, 138, 0.2), rgba(250, 204, 21, 0.25)); border-color: rgba(250, 204, 21, 0.6);">
      <span class="emoji">🔦</span>
      <div>
        <div class="title" style="color:#fef08a;">Torch Mode (Full Light)</div>
        <div class="desc">All 100% OLED Pixels White at Maximum Brightness</div>
      </div>
    </div>
  </div>

  <!-- Wireless Web OTA Firmware Update -->
  <div class="studio-card" style="margin-top:18px; border-color:rgba(16, 185, 129, 0.35);">
    <div style="font-weight:700; font-size:14px; color:#34d399; display:flex; align-items:center; gap:6px; margin-bottom:8px;">
      <span>📡</span> OTA Firmware Update
    </div>
    <div style="display:flex; flex-direction:column; gap:8px;">
      <input type="password" id="otaPass" placeholder="OTA Password"
             style="background:rgba(9, 13, 22, 0.85); border:1px solid rgba(255,255,255,0.18); color:#f8fafc; border-radius:8px; padding:8px 10px; font-size:12px; outline:none;">
      <div style="display:flex; gap:8px; align-items:center; flex-wrap:wrap;">
        <input type="file" id="otaFile" accept=".bin"
               style="flex:1; min-width:160px; font-size:11px; color:var(--text-dim);">
        <button id="otaBtn" onclick="uploadOTA()"
                style="background:linear-gradient(135deg, #10b981, #06b6d4); border:none; border-radius:8px; color:#fff; font-weight:700; padding:8px 14px; font-size:12px; cursor:pointer;">
          Update Firmware
        </button>
      </div>
      <div id="otaProgWrap" style="display:none; background:rgba(0,0,0,0.4); border-radius:6px; height:10px; overflow:hidden;">
        <div id="otaProgBar" style="width:0%; height:100%; background:linear-gradient(90deg, #10b981, #38bdf8); transition:width 0.15s;"></div>
      </div>
      <div id="otaStatus" style="font-size:11px; color:var(--text-dim);"></div>
    </div>
  </div>

  <footer>
    ESP32-C3 SuperMini • 0.96" SSD1306 (128x64) • OTA Enabled
  </footer>

  <script>
    var AVAILABLE_FACES = [
      { id: 'time', name: '🕒 Digital Time (Live)' },
      { id: 'date', name: '📅 Today Date' },
      { id: 'clock', name: '🕒 Smart Clock (Auto)' },
      { id: 'stats', name: '🌡️ Temp & Battery' },
      { id: 'idle', name: '👀 Normal (Blink)' },
      { id: 'happy', name: '😊 Happy Smile' },
      { id: 'love', name: '😍 Love Hearts' },
      { id: 'wink', name: '😉 Playful Wink' },
      { id: 'cool', name: '😎 Cool Shades' },
      { id: 'sleepy', name: '😴 Sleepy Zzz' },
      { id: 'angry', name: '😡 Angry' },
      { id: 'sad', name: '😢 Sad Tear' },
      { id: 'surprised', name: '😲 Shocked' },
      { id: 'laughing', name: '😆 Laughing XD' },
      { id: 'confused', name: '🤨 Confused' },
      { id: 'dizzy', name: '😵 Dizzy' },
      { id: 'birthday', name: '🎂 Birthday' },
      { id: 'diwali', name: '🪔 Diwali Celebration' },
      { id: 'ram', name: '🏹 Jai Shri Ram' },
      { id: 'fireworks', name: '🎆 Patake/Fireworks' },
      { id: 'torch', name: '🔦 Torch (Full Light)' }
    ];

    var currentPlaylist = [
      { face: 'time', duration: 4 },
      { face: 'date', duration: 3 },
      { face: 'happy', duration: 4 },
      { face: 'cool', duration: 3 }
    ];
    var isSlideshowActive = false;
    var dragSrcIdx = -1;
    var playlistSaveTimer = null;

    function renderPlaylistUI() {
      var cont = document.getElementById('playlistList');
      if (!cont) return;
      cont.innerHTML = '';

      currentPlaylist.forEach(function(item, idx) {
        var row = document.createElement('div');
        row.className = 'slide-item';
        row.draggable = true;

        row.addEventListener('dragstart', function(e) {
          dragSrcIdx = idx;
          row.classList.add('dragging');
          e.dataTransfer.effectAllowed = 'move';
        });
        row.addEventListener('dragend', function() {
          row.classList.remove('dragging');
        });
        row.addEventListener('dragover', function(e) {
          e.preventDefault();
          e.dataTransfer.dropEffect = 'move';
        });
        row.addEventListener('drop', function(e) {
          e.preventDefault();
          if (dragSrcIdx !== -1 && dragSrcIdx !== idx) {
            var moved = currentPlaylist.splice(dragSrcIdx, 1)[0];
            currentPlaylist.splice(idx, 0, moved);
            renderPlaylistUI();
            sendPlaylistToESP32();
          }
        });

        var reorderCol = document.createElement('div');
        reorderCol.className = 'reorder-col';
        reorderCol.innerHTML = '<button class="reorder-btn" onclick="moveSlide(' + idx + ', -1)">▲</button>' +
                               '<button class="reorder-btn" onclick="moveSlide(' + idx + ', 1)">▼</button>';
        row.appendChild(reorderCol);

        var sel = document.createElement('select');
        sel.className = 'slide-select';
        AVAILABLE_FACES.forEach(function(f) {
          var opt = document.createElement('option');
          opt.value = f.id;
          opt.innerText = f.name;
          if (f.id === item.face) opt.selected = true;
          sel.appendChild(opt);
        });
        sel.onchange = function() {
          item.face = sel.value;
          sendPlaylistToESP32();
        };
        row.appendChild(sel);

        var durCtrl = document.createElement('div');
        durCtrl.className = 'dur-ctrl';
        durCtrl.innerHTML = '<button class="step-btn" onclick="changeSlideDuration(' + idx + ', -1)">-</button>' +
                            '<span class="dur-val">' + item.duration + 's</span>' +
                            '<button class="step-btn" onclick="changeSlideDuration(' + idx + ', 1)">+</button>';
        row.appendChild(durCtrl);

        var delBtn = document.createElement('button');
        delBtn.className = 'del-btn';
        delBtn.innerHTML = '✕';
        delBtn.title = 'Remove Slide';
        delBtn.onclick = function() {
          removeSlideItem(idx);
        };
        row.appendChild(delBtn);

        cont.appendChild(row);
      });
    }

    function addSlideItem() {
      if (currentPlaylist.length >= 16) {
        alert('Maximum 16 slides allowed!');
        return;
      }
      currentPlaylist.push({ face: 'happy', duration: 3 });
      renderPlaylistUI();
      sendPlaylistToESP32();
    }

    function removeSlideItem(idx) {
      if (currentPlaylist.length <= 1) {
        alert('At least 1 slide is required in playlist!');
        return;
      }
      currentPlaylist.splice(idx, 1);
      renderPlaylistUI();
      sendPlaylistToESP32();
    }

    function changeSlideDuration(idx, delta) {
      var newDur = currentPlaylist[idx].duration + delta;
      if (newDur >= 1 && newDur <= 60) {
        currentPlaylist[idx].duration = newDur;
        renderPlaylistUI();
        sendPlaylistToESP32();
      }
    }

    function moveSlide(idx, delta) {
      var target = idx + delta;
      if (target >= 0 && target < currentPlaylist.length) {
        var item = currentPlaylist.splice(idx, 1)[0];
        currentPlaylist.splice(target, 0, item);
        renderPlaylistUI();
        sendPlaylistToESP32();
      }
    }

    function toggleSlideshow() {
      isSlideshowActive = !isSlideshowActive;
      updateSlideshowUI();
      sendPlaylistToESP32();
    }

    function updateSlideshowUI() {
      var btn = document.getElementById('slideshowToggleBtn');
      var label = document.getElementById('currentLabel');
      if (isSlideshowActive) {
        if (btn) {
          btn.innerText = '⏸ Stop Slideshow';
          btn.style.background = 'linear-gradient(135deg, #ef4444, #f59e0b)';
        }
        if (label) {
          label.innerText = '🎬 SLIDESHOW RUNNING';
          label.style.color = '#38bdf8';
        }
        document.querySelectorAll('.card').forEach(function(c) { c.classList.remove('selected'); });
      } else {
        if (btn) {
          btn.innerText = '▶ Start Slideshow';
          btn.style.background = 'linear-gradient(135deg, #10b981, #06b6d4)';
        }
        if (label) {
          label.innerText = 'SINGLE MODE';
          label.style.color = '#a5b4fc';
        }
      }
    }

    function sendPlaylistToESP32() {
      var badge = document.getElementById('slideSavedBadge');
      if (badge) badge.innerText = 'Saving...';
      if (playlistSaveTimer) clearTimeout(playlistSaveTimer);
      playlistSaveTimer = setTimeout(function() {
        playlistSaveTimer = null;
        var items = currentPlaylist.map(function(item) {
          return item.face + ':' + item.duration;
        }).join(',');
        fetch('/setslides?active=' + (isSlideshowActive ? '1' : '0') + '&items=' + encodeURIComponent(items))
          .then(function(r) {
            if (!r.ok) throw new Error('HTTP ' + r.status);
            if (badge) {
              badge.innerText = 'Saved ✓';
              setTimeout(function() { if (badge) badge.innerText = ''; }, 2000);
            }
          })
          .catch(function(e) {
            console.error('Slideshow update failed:', e);
            if (badge) badge.innerText = 'Error';
          });
      }, 500);
    }

    function loadSavedSlides() {
      return fetch('/getslides')
        .then(function(r) { return r.json(); })
        .then(function(data) {
          if (data) {
            if (Array.isArray(data.slides) && data.slides.length > 0) {
              currentPlaylist = data.slides;
            }
            if (data.bdayName && data.bdayName.length > 0) {
              var inp = document.getElementById('bdayInput');
              if (inp) inp.value = data.bdayName.toUpperCase();
            }
            isSlideshowActive = !!data.active;
            renderPlaylistUI();
            updateSlideshowUI();

            if (!isSlideshowActive && data.currentFace) {
              document.querySelectorAll('.card').forEach(function(c) { c.classList.remove('selected'); });
              var card = document.getElementById('card_' + data.currentFace);
              if (card) card.classList.add('selected');
              var curLbl = document.getElementById('currentLabel');
              if (curLbl) curLbl.innerText = data.currentFace.toUpperCase() + ' (LOCKED)';
            }
          }
        })
        .catch(function(err) {
          console.log('Error loading saved slides:', err);
          renderPlaylistUI();
        });
    }

    function syncTimeWithDevice() {
      var now = new Date();
      var epoch = Math.floor(now.getTime() / 1000);
      var tzMinutes = -now.getTimezoneOffset();
      fetch('/synctime?epoch=' + epoch + '&tz=' + tzMinutes)
        .then(function(r) { return r.text(); })
        .then(function(msg) {
          console.log('Time Sync:', msg);
          var btn = document.getElementById('syncBtn');
          if (btn) {
            var tStr = now.toLocaleTimeString([], {hour: '2-digit', minute:'2-digit'});
            btn.innerHTML = '✓ Time Synced (' + tStr + ')';
            btn.style.color = '#34d399';
            btn.style.borderColor = '#10b981';
            btn.style.background = 'rgba(16, 185, 129, 0.2)';
          }
        })
        .catch(function(err) { console.error('Time Sync error:', err); });
    }

    function setFace(face, label, el, extraQuery) {
      if (navigator.vibrate) navigator.vibrate(30);

      if (playlistSaveTimer) {
        clearTimeout(playlistSaveTimer);
        playlistSaveTimer = null;
      }

      isSlideshowActive = false;
      updateSlideshowUI();

      document.querySelectorAll('.card').forEach(function(c) { c.classList.remove('selected'); });
      if (el) el.classList.add('selected');
      document.getElementById('currentLabel').innerText = label + ' (LOCKED)';

      var url = '/set?face=' + encodeURIComponent(face) + (extraQuery || '');
      fetch(url).catch(function(err) { console.log(err); });
    }

    function saveAndPlayBday() {
      var inp = document.getElementById('bdayInput');
      var name = inp ? inp.value.trim() : 'BUDDY';
      if (name.length > 10) name = name.substring(0, 10);
      if (name.length === 0) name = 'BUDDY';
      if (inp) inp.value = name.toUpperCase();

      var card = document.getElementById('card_birthday');
      setFace('birthday', 'HBD ' + name.toUpperCase() + ' 🎂', card, '&name=' + encodeURIComponent(name));
    }

    function selectBirthday(el) {
      var inp = document.getElementById('bdayInput');
      var name = (inp && inp.value.trim().length > 0) ? inp.value.trim() : 'BUDDY';
      setFace('birthday', 'HBD ' + name.toUpperCase() + ' 🎂', el);
    }

    function uploadOTA() {
      var pass = document.getElementById('otaPass').value;
      var fileInp = document.getElementById('otaFile');
      var status = document.getElementById('otaStatus');
      var wrap = document.getElementById('otaProgWrap');
      var bar = document.getElementById('otaProgBar');
      var btn = document.getElementById('otaBtn');

      if (!pass) {
        status.style.color = '#f87171';
        status.innerText = 'Please enter OTA password.';
        return;
      }
      if (!fileInp.files || !fileInp.files[0]) {
        status.style.color = '#f87171';
        status.innerText = 'Please select a firmware .bin file.';
        return;
      }

      var fd = new FormData();
      fd.append('update', fileInp.files[0]);

      var xhr = new XMLHttpRequest();
      xhr.open('POST', '/update?pass=' + encodeURIComponent(pass), true);
      xhr.setRequestHeader('X-OTA-Pass', pass);

      wrap.style.display = 'block';
      bar.style.width = '0%';
      status.style.color = '#38bdf8';
      status.innerText = 'Uploading firmware... 0%';
      btn.disabled = true;

      xhr.upload.onprogress = function(e) {
        if (e.lengthComputable) {
          var pct = Math.round((e.loaded / e.total) * 100);
          bar.style.width = pct + '%';
          status.innerText = 'Uploading firmware... ' + pct + '%';
        }
      };

      xhr.onload = function() {
        btn.disabled = false;
        if (xhr.status === 200) {
          bar.style.width = '100%';
          status.style.color = '#34d399';
          status.innerText = 'Update complete! Rebooting device...';
        } else if (xhr.status === 401) {
          status.style.color = '#f87171';
          status.innerText = 'Unauthorized: Wrong OTA password.';
        } else {
          status.style.color = '#f87171';
          status.innerText = 'Update failed (' + xhr.status + '): ' + xhr.responseText;
        }
      };

      xhr.onerror = function() {
        btn.disabled = false;
        status.style.color = '#f87171';
        status.innerText = 'Network error during upload.';
      };

      xhr.send(fd);
    }

    function fetchLiveStats() {
      fetch('/getstats')
        .then(function(r) { return r.json(); })
        .then(function(d) {
          var tEl = document.getElementById('liveTemp');
          var bEl = document.getElementById('liveBat');
          if (tEl) {
            if (d.ntcOk) {
              tEl.innerText = Number(d.tempC).toFixed(1) + ' °C';
              tEl.style.color = (d.tempC > 38) ? '#f87171' : ((d.tempC < 16) ? '#60a5fa' : '#38bdf8');
            } else {
              tEl.innerText = 'No NTC';
              tEl.style.color = '#94a3b8';
            }
          }
          if (bEl) {
            if (d.batOk) {
              bEl.innerText = d.batPct + '% (' + Number(d.batVolt).toFixed(2) + 'V)';
              bEl.style.color = (d.batPct >= 50) ? '#34d399' : ((d.batPct >= 20) ? '#fbbf24' : '#f87171');
            } else {
              bEl.innerText = 'No Bat';
              bEl.style.color = '#94a3b8';
            }
          }
        })
        .catch(function() {});
    }

    window.addEventListener('DOMContentLoaded', function() {
      loadSavedSlides().finally(function() {
        syncTimeWithDevice();
        fetchLiveStats();
      });
      setInterval(syncTimeWithDevice, 30000);
      setInterval(fetchLiveStats, 3000);
    });
  </script>
</body>
</html>
)rawliteral";
