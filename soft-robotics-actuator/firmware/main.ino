// ============================================================
//  Soft Robotics Actuator — Main Firmware
//  Author  : [Your Name]
//  Hardware: Arduino Uno + ULN2003 + 4x Solenoid Valves + BMP280
//  Version : 1.0
// ============================================================

#include <Wire.h>
#include <Adafruit_BMP280.h>
#include "valve_control.h"
#include "pid_controller.h"
#include "pressure_sensor.h"

// ── Pin Definitions ──────────────────────────────────────────
#define VALVE_INFLATE_PIN   3   // Inflate valve (NC solenoid)
#define VALVE_VENT_PIN      4   // Vent / exhaust valve
#define VALVE_3_PIN         5   // Actuator 2 inflate
#define VALVE_4_PIN         6   // Actuator 2 vent
#define LED_STATUS          13  // Onboard LED for status

// ── System Config ────────────────────────────────────────────
#define TARGET_PRESSURE_PSI   10.0   // Desired operating pressure
#define PRESSURE_TOLERANCE    0.5    // Acceptable deadband (PSI)
#define CONTROL_CYCLE_MS      200    // PID loop period (ms)
#define SERIAL_BAUD           9600

// ── Global Objects ───────────────────────────────────────────
Adafruit_BMP280 bmp;
PIDController   pid(2.0f, 0.5f, 0.1f);   // Kp, Ki, Kd — tune these
PressureSensor  sensor(&bmp);

// ── Setup ─────────────────────────────────────────────────────
void setup() {
  Serial.begin(SERIAL_BAUD);
  pinMode(LED_STATUS, OUTPUT);

  // Sensor init
  if (!sensor.begin()) {
    Serial.println("[ERROR] BMP280 not found. Check SDA->A4, SCL->A5, power->3.3V");
    while (true) {
      digitalWrite(LED_STATUS, !digitalRead(LED_STATUS));
      delay(300);
    }
  }

  // Valve init — all closed by default
  initValves(VALVE_INFLATE_PIN, VALVE_VENT_PIN, VALVE_3_PIN, VALVE_4_PIN);

  digitalWrite(LED_STATUS, HIGH);
  Serial.println("[READY] Soft Robotics Actuator v1.0");
  Serial.println("Format: P:<current_psi> T:<target_psi> PID:<output>");
}

// ── Main Loop ─────────────────────────────────────────────────
void loop() {
  float currentPSI = sensor.readPSI();
  float pidOutput  = pid.compute(TARGET_PRESSURE_PSI, currentPSI);

  // Control logic
  if (pidOutput > PRESSURE_TOLERANCE) {
    // Below target — open inflate, close vent
    openValve(VALVE_INFLATE_PIN);
    closeValve(VALVE_VENT_PIN);
  } else if (pidOutput < -PRESSURE_TOLERANCE) {
    // Above target — close inflate, open vent
    closeValve(VALVE_INFLATE_PIN);
    openValve(VALVE_VENT_PIN);
  } else {
    // Within deadband — hold position
    closeValve(VALVE_INFLATE_PIN);
    closeValve(VALVE_VENT_PIN);
  }

  // Serial log (use Arduino Serial Plotter for live graph)
  Serial.print("P:");    Serial.print(currentPSI, 2);
  Serial.print(" T:");   Serial.print(TARGET_PRESSURE_PSI, 2);
  Serial.print(" PID:"); Serial.println(pidOutput, 3);

  delay(CONTROL_CYCLE_MS);
}

// ── Demo: Bio-inspired locomotion sequence ────────────────────
// Call runLocomotionDemo() from Serial input or button
void runLocomotionDemo() {
  Serial.println("[DEMO] Running locomotion sequence...");
  for (int cycle = 0; cycle < 3; cycle++) {
    runSequence(300);   // defined in valve_control.h
    delay(500);
  }
  closeAllValves();
  pid.reset();
  Serial.println("[DEMO] Done.");
}
