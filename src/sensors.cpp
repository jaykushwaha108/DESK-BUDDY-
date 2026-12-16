#include "app_state.h"

// Piecewise Li-Ion/LiPo Voltage-to-Percentage Lookup Table
// Calibrated for TP4056 full-charge blue LED threshold (4.10V = 100%)
int calcBatteryPercent(float v) {
  static const float volts[] = { 4.10f, 4.00f, 3.93f, 3.87f, 3.82f, 3.77f, 3.73f, 3.69f, 3.64f, 3.55f, 3.30f };
  static const int pcts[]    = { 100,   90,    80,    70,    60,    50,    40,    30,    20,    10,    0 };
  const int n = sizeof(volts) / sizeof(volts[0]);

  if (v >= volts[0]) return 100;
  if (v <= volts[n - 1]) return 0;

  for (int i = 0; i < n - 1; i++) {
    if (v >= volts[i + 1]) {
      float frac = (v - volts[i + 1]) / (volts[i] - volts[i + 1]);
      return pcts[i + 1] + (int)(frac * (pcts[i] - pcts[i + 1]) + 0.5f);
    }
  }
  return 0;
}

// Read 10k NTC & Battery VDR with 16x oversampling + EMA smoothing
void updateSensors(bool immediate) {
  uint32_t ntcSum = 0;
  uint32_t batSum = 0;
  for (int i = 0; i < 16; i++) {
    ntcSum += analogReadMilliVolts(NTC_PIN);
    batSum += analogReadMilliVolts(BAT_PIN);
  }

  float ntcMv = (float)ntcSum / 16.0f;
  if (ntcMv < 50.0f || ntcMv > (NTC_VCC_MV - 50.0f)) {
    ntcConnected = false;
  } else {
    float rNtc = NTC_SERIES_OHM * (ntcMv / (NTC_VCC_MV - ntcMv));
    float invT = (1.0f / 298.15f) + (logf(rNtc / NTC_NOMINAL_OHM) / NTC_BETA);
    float rawTemp = (1.0f / invT) - 273.15f;
    if (immediate || !ntcConnected) {
      currentTempC = rawTemp;
    } else {
      currentTempC = 0.25f * rawTemp + 0.75f * currentTempC;
    }
    ntcConnected = true;
  }

  float batPinMv = (float)batSum / 16.0f;
  float rawVolt = (batPinMv / 1000.0f) * BAT_DIV_RATIO * BAT_CAL_FACTOR;
  if (rawVolt < 1.0f) {
    batConnected = false;
    currentBatVolt = 0.0f;
    currentBatPct = 0;
  } else {
    if (immediate || !batConnected) {
      currentBatVolt = rawVolt;
    } else {
      currentBatVolt = 0.20f * rawVolt + 0.80f * currentBatVolt;
    }
    batConnected = true;
    currentBatPct = calcBatteryPercent(currentBatVolt);
  }
}
