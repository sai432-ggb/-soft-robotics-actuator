// ============================================================
//  pressure_sensor.h — BMP280 Pressure Sensor Wrapper
//  Reads raw hPa and converts to PSI for control logic
// ============================================================

#ifndef PRESSURE_SENSOR_H
#define PRESSURE_SENSOR_H

#include <Adafruit_BMP280.h>

// Conversion: 1 hPa = 0.014503774 PSI
#define HPA_TO_PSI 0.014503774f

// Baseline atmospheric pressure (will be calibrated on startup)
static float _baselineHPA = 1013.25f;

class PressureSensor {
public:
  PressureSensor(Adafruit_BMP280* bmp) : _bmp(bmp) {}

  // ── Init — returns false if sensor not found ───────────────
  bool begin(uint8_t addr = 0x76) {
    if (!_bmp->begin(addr)) {
      // Try alternate address
      if (!_bmp->begin(0x77)) return false;
    }
    // Sample baseline at startup (ambient atmospheric)
    _baselineHPA = _bmp->readPressure() / 100.0f;
    return true;
  }

  // ── Read gauge pressure in PSI (relative to atmosphere) ────
  float readPSI() {
    float absoluteHPA = _bmp->readPressure() / 100.0f;
    float gaugeHPA    = absoluteHPA - _baselineHPA;
    return gaugeHPA * HPA_TO_PSI;
  }

  // ── Read raw hPa (absolute) ─────────────────────────────────
  float readHPA() {
    return _bmp->readPressure() / 100.0f;
  }

  // ── Recalibrate baseline (call when vented to atmosphere) ───
  void recalibrate() {
    _baselineHPA = _bmp->readPressure() / 100.0f;
  }

private:
  Adafruit_BMP280* _bmp;
};

#endif // PRESSURE_SENSOR_H
