#pragma once

// ==========================================
// HARDWARE & DISPLAY SETTINGS (ESP32-C3 SuperMini)
// ==========================================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Pins as per ESP32-C3 SuperMini GPIO6 = SDA, GPIO7 = SCL
#define I2C_SDA 6
#define I2C_SCL 7
#define STATUS_LED 8 // ESP32-C3 SuperMini Onboard Blue LED

// Set to 1 ONLY if experiencing brownout resets on unstable power rails without a bulk decoupling capacitor
#define DISABLE_BROWNOUT 0

// ==========================================
// SENSORS: 10k NTC Thermistor & Battery VDR (ADC1 Pins — Safe with Wi-Fi)
// ==========================================
#define NTC_PIN 3                 // GPIO 3 (ADC1_CH3): 3.3V -> 10k -> GPIO3 -> 10k NTC -> GND
#define BAT_PIN 4                 // GPIO 4 (ADC1_CH4): BAT+ -> 100k -> GPIO4 -> 100k -> GND
#define NTC_SERIES_OHM 10000.0f   // Fixed series resistor (10k ohm)
#define NTC_NOMINAL_OHM 10000.0f  // NTC resistance at 25C (10k ohm)
#define NTC_BETA 3950.0f          // NTC Beta coefficient
#define NTC_VCC_MV 3300.0f        // ESP32-C3 3.3V rail in mV
#define BAT_DIV_RATIO 2.0f        // (R1 + R2) / R2 = (100k + 100k) / 100k = 2.0
#define BAT_CAL_FACTOR 1.00f      // Fine-tune multiplier if multimeter differs slightly

// ==========================================
// WI-FI ACCESS POINT & OTA CREDENTIALS
// NOTE: Change both AP_PASS and OTA_PASS before field deployment!
// ==========================================
#define AP_SSID_STR "my bot"
#define AP_PASS_STR "88888888"
#define OTA_PASS_STR "88888888"
#define DNS_PORT_NUM 53

// ==========================================
// TIMING & PLAYLIST CONSTANTS
// ==========================================
#define MAX_SLIDES 16
#define TRANSITION_DURATION_MS 400
#define FACE_FRAME_MS 140
#define ANIM_INTERVAL_MS 40
#define SENSOR_READ_INTERVAL_MS 500
