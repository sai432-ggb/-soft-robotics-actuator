// ============================================================
//  pid_controller.h — Lightweight PID Controller
//  Used for closed-loop pressure regulation
// ============================================================

#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

#include <Arduino.h>

class PIDController {
public:
  // ── Constructor — pass in tuning gains ─────────────────────
  PIDController(float kp, float ki, float kd)
    : _kp(kp), _ki(ki), _kd(kd),
      _prevError(0.0f), _integral(0.0f), _lastTime(0) {}

  // ── Compute — call every control cycle ────────────────────
  //    setpoint : desired value (e.g. target PSI)
  //    measured : current sensor reading
  //    returns  : control output (-100 to +100)
  float compute(float setpoint, float measured) {
    unsigned long now = millis();
    float dt = (now - _lastTime) / 1000.0f;
    if (dt <= 0.0f) dt = 0.001f;   // guard against zero dt

    float error      = setpoint - measured;

    // Integral with anti-windup clamp
    _integral += error * dt;
    _integral  = constrain(_integral, -20.0f, 20.0f);

    float derivative = (error - _prevError) / dt;
    float output     = _kp * error + _ki * _integral + _kd * derivative;

    _prevError = error;
    _lastTime  = now;

    return constrain(output, -100.0f, 100.0f);
  }

  // ── Reset internal state (call after mode change) ──────────
  void reset() {
    _integral  = 0.0f;
    _prevError = 0.0f;
    _lastTime  = 0;
  }

  // ── Live gain update (useful for serial tuning) ────────────
  void setGains(float kp, float ki, float kd) {
    _kp = kp; _ki = ki; _kd = kd;
  }

private:
  float         _kp, _ki, _kd;
  float         _prevError;
  float         _integral;
  unsigned long _lastTime;
};

#endif // PID_CONTROLLER_H
