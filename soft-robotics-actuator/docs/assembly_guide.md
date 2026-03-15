# Assembly Guide — Soft Robotics Actuator

## Prerequisites
- 3D printer access (or outsource to a local print shop)
- Ecoflex 00-30 silicone (Part A + B)
- Arduino IDE installed with `Adafruit BMP280` library
- Basic soldering tools

---

## Phase 1 — Mould Design & 3D Printing

1. Open Fusion 360 (free for students) or FreeCAD.
2. Model a PneuNet finger: **120mm long × 25mm wide × 20mm tall**, 5 chambers, 8mm wall thickness.
3. Design as 2-part mould:
   - **Top mould** — creates the chamber voids (the "fingers")
   - **Base mould** — flat bottom + 6mm inlet port on the side
4. Add 0.5° draft angles on all vertical walls.
5. Export both halves as `.stl` and place files in `hardware/mould_design/`.
6. Print at **0.2mm layer height, 30% infill, PLA or PETG**.
7. Sand the mould interior faces with 400-grit sandpaper for a smoother cast surface.

---

## Phase 2 — Silicone Casting

### Pour 1 — Top body (chambers)
1. Spray mould release on all mould surfaces.
2. Mix Ecoflex Part A + Part B **1:1 by weight** (use a kitchen scale).
3. Stir gently for 3 minutes — avoid whipping in air.
4. Degas: place cup in vacuum chamber for 90 seconds, OR tap firmly on the table 30 times.
5. Pour slowly into the top mould from one end, letting it flow naturally.
6. Cure at **room temperature for 4 hours** (or 30 min at 65°C in an oven).
7. Demould slowly from one corner — do not pull straight up.

### Pour 2 — Base layer with strain limiter
1. Cut nylon/canvas fabric to the actuator footprint dimensions (120mm × 25mm).
2. Mix a small batch of Ecoflex (same ratio).
3. Pour a thin 3mm layer into the base mould.
4. Press the fabric sheet flat into the wet silicone.
5. Place the cured top body on top and press gently.
6. Cure fully — minimum 4 hours.

### Finishing
- Insert a **6mm push-fit barb fitting** into the side inlet port.
- If the seal leaks: apply a bead of Ecoflex around the barb base and cure again.
- Test for leaks by pressurising to 5 PSI and checking for hissing or bubbles (submerge in water).

---

## Phase 3 — Electronics Wiring

### Power rails
| Rail | Source | Powers |
|------|--------|--------|
| 12V  | PSU    | Solenoid coils, ULN2003 VCC |
| 5V   | LM7805 | Arduino Vin |
| 3.3V | Arduino 3.3V pin | BMP280 sensor |

### Step-by-step wiring
1. **ULN2003A inputs** → Arduino pins D3, D4, D5, D6.
2. **ULN2003A outputs** → one terminal of each solenoid coil.
3. **Other solenoid terminal** → 12V rail.
4. **1N4007 diode** across each solenoid: cathode (band) to 12V side.
5. **BMP280**: SDA → A4, SCL → A5, VCC → 3.3V, GND → GND.
6. **Common ground**: join Arduino GND + PSU GND + ULN2003 GND at one node.

> ⚠️ The common ground connection is the most frequently missed step. Without it the circuit will not work.

---

## Phase 4 — Pneumatic Circuit

```
[Compressor] → [Regulator] → [Check valve] → [Trunk line]
                                                   |
                              ┌────────────────────┤
                         [Valve 1]            [Valve 2]
                              |                    |
                        [Actuator 1]         [Actuator 2]
```

1. Set regulator to **8 PSI** before first power-on.
2. Keep tubing runs under 30 cm for fast valve response.
3. Safety relief valve must be on the trunk line, rated 25 PSI.

---

## Phase 5 — Software Setup

```bash
# In Arduino IDE:
# Tools → Manage Libraries → search "Adafruit BMP280" → Install
# Select: Board = Arduino Uno, Port = your COM port
# Open firmware/main.ino → Upload
```

Open **Serial Monitor** at 9600 baud. You should see:
```
[READY] Soft Robotics Actuator v1.0
P:0.00 T:10.00 PID:20.00
```

For the Python live graph:
```bash
cd python_gui
pip install -r requirements.txt
python serial_monitor.py --port COM3   # Windows
python serial_monitor.py --port /dev/ttyUSB0   # Linux
```

---

## PID Tuning Steps

Start with `Kp=1.0, Ki=0, Kd=0` in `main.ino`. Then:

1. Increase Kp until pressure reaches target quickly without oscillating.
2. Add small Ki (try 0.1) to remove steady-state error.
3. Add small Kd (try 0.05) to reduce overshoot.
4. Use Arduino **Serial Plotter** (Tools → Serial Plotter) to see the live graph visually.
