"""
serial_monitor.py — Real-time pressure data visualiser
Reads Serial output from Arduino and plots live pressure graph.

Usage:
    python serial_monitor.py --port COM3 --baud 9600   (Windows)
    python serial_monitor.py --port /dev/ttyUSB0        (Linux/Mac)

Install dependencies:
    pip install pyserial matplotlib
"""

import serial
import argparse
import time
import re
import matplotlib.pyplot as plt
import matplotlib.animation as animation
from collections import deque

# ── Config ────────────────────────────────────────────────────
MAX_POINTS   = 200      # rolling window of data points
TARGET_COLOR = "#1D9E75"
ACTUAL_COLOR = "#185FA5"

# ── Argument parsing ──────────────────────────────────────────
parser = argparse.ArgumentParser(description="Soft Robotics Serial Monitor")
parser.add_argument("--port",  default="COM3",       help="Serial port")
parser.add_argument("--baud",  default=9600, type=int, help="Baud rate")
args = parser.parse_args()

# ── Data buffers ──────────────────────────────────────────────
times    = deque(maxlen=MAX_POINTS)
actuals  = deque(maxlen=MAX_POINTS)
targets  = deque(maxlen=MAX_POINTS)
start_t  = time.time()

# ── Serial connection ─────────────────────────────────────────
try:
    ser = serial.Serial(args.port, args.baud, timeout=1)
    print(f"[OK] Connected to {args.port} at {args.baud} baud")
except serial.SerialException as e:
    print(f"[ERROR] Could not open port: {e}")
    exit(1)

# ── Parse Arduino line: "P:10.23 T:10.00 PID:0.45" ───────────
def parse_line(line: str):
    try:
        p = re.search(r"P:([-\d.]+)", line)
        t = re.search(r"T:([-\d.]+)", line)
        if p and t:
            return float(p.group(1)), float(t.group(1))
    except Exception:
        pass
    return None, None

# ── Plot setup ────────────────────────────────────────────────
fig, ax = plt.subplots(figsize=(10, 5))
fig.patch.set_facecolor("#f8f8f8")
ax.set_facecolor("#ffffff")
ax.set_title("Soft Robotics Actuator — Live Pressure", fontsize=14)
ax.set_xlabel("Time (s)")
ax.set_ylabel("Pressure (PSI)")
ax.grid(True, linewidth=0.5, alpha=0.5)
line_actual, = ax.plot([], [], color=ACTUAL_COLOR, lw=2, label="Actual PSI")
line_target, = ax.plot([], [], color=TARGET_COLOR, lw=1.5,
                       linestyle="--", label="Target PSI")
ax.legend(loc="upper right")

def update(_frame):
    try:
        raw = ser.readline().decode("utf-8", errors="ignore").strip()
        if raw:
            actual, target = parse_line(raw)
            if actual is not None:
                t = time.time() - start_t
                times.append(t)
                actuals.append(actual)
                targets.append(target)
                line_actual.set_data(list(times), list(actuals))
                line_target.set_data(list(times), list(targets))
                if len(times) > 1:
                    ax.set_xlim(times[0], times[-1] + 1)
                    all_vals = list(actuals) + list(targets)
                    ax.set_ylim(min(all_vals) - 1, max(all_vals) + 1)
    except Exception:
        pass
    return line_actual, line_target

ani = animation.FuncAnimation(fig, update, interval=50, blit=False)
plt.tight_layout()
plt.show()
ser.close()
