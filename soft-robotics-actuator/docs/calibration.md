# Calibration Guide

## Pressure Sensor Baseline Calibration

The BMP280 reads absolute atmospheric pressure (~1013 hPa at sea level).
To get gauge pressure (relative to atmosphere), `pressure_sensor.h` captures
a baseline reading on startup automatically.

**To recalibrate:**
1. Vent all actuators to atmosphere (open vent valves, turn off compressor).
2. Call `sensor.recalibrate()` in your sketch (or press Reset on Arduino).
3. The new atmospheric baseline is captured.

---

## PID Gain Reference

| Parameter | Start Value | Effect of Increasing |
|-----------|-------------|----------------------|
| Kp        | 1.0         | Faster response, but more overshoot |
| Ki        | 0.1         | Removes steady-state error, risk of windup |
| Kd        | 0.05        | Reduces overshoot, can amplify noise |

Anti-windup clamp is set to ±20 in `pid_controller.h`. Adjust if your
pressure range is very different from 0–15 PSI.

---

## Bending Angle vs Pressure (Record Your Data Here)

| Pressure (PSI) | Bending Angle (°) | Notes |
|----------------|-------------------|-------|
| 2              |                   |       |
| 4              |                   |       |
| 6              |                   |       |
| 8              |                   |       |
| 10             |                   |       |
| 12             |                   |       |

Fill this table in after testing. Add it to your README results section.
