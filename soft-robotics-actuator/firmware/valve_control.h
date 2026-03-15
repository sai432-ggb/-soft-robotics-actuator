// ============================================================
//  valve_control.h — Solenoid Valve Abstraction Layer
//  Controls up to 4 solenoid valves via digital output pins
// ============================================================

#ifndef VALVE_CONTROL_H
#define VALVE_CONTROL_H

#include <Arduino.h>

// Internal state
static int  _vPins[4];
static int  _vCount = 0;

// ── Initialise all valve pins as OUTPUT, default LOW (closed) ─
inline void initValves(int p1, int p2, int p3, int p4) {
  _vPins[0] = p1; _vPins[1] = p2;
  _vPins[2] = p3; _vPins[3] = p4;
  _vCount = 4;
  for (int i = 0; i < _vCount; i++) {
    pinMode(_vPins[i], OUTPUT);
    digitalWrite(_vPins[i], LOW);  // NC valves — safe default = closed
  }
}

// ── Single valve control ──────────────────────────────────────
inline void openValve(int pin)  { digitalWrite(pin, HIGH); }
inline void closeValve(int pin) { digitalWrite(pin, LOW);  }

// ── Close all valves immediately (emergency stop) ─────────────
inline void closeAllValves() {
  for (int i = 0; i < _vCount; i++)
    digitalWrite(_vPins[i], LOW);
}

// ── Sequential firing — simulates peristaltic / locomotion motion
//    Fires each valve in order, then closes before firing next
inline void runSequence(int delayMs) {
  for (int i = 0; i < _vCount; i++) {
    openValve(_vPins[i]);
    delay(delayMs);
    closeValve(_vPins[i]);
    delay(delayMs / 2);
  }
}

// ── Grasping pattern — inflate all simultaneously, then release
inline void runGrasp(int holdMs) {
  for (int i = 0; i < _vCount; i++) openValve(_vPins[i]);
  delay(holdMs);
  closeAllValves();
}

#endif // VALVE_CONTROL_H
