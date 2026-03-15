# How to Push This Project to GitHub

## Step 1 — Create the repo on GitHub
1. Go to https://github.com/new
2. Repository name: `soft-robotics-actuator`
3. Description: "Pneumatic soft robotic actuator with Arduino and solenoid valve control"
4. Set to **Public**
5. Do NOT tick "Add README" — you already have one
6. Click **Create repository**

## Step 2 — Extract the downloaded zip
Extract the folder `soft-robotics-actuator/` anywhere on your computer (Desktop is fine).

## Step 3 — Open terminal / command prompt
- Windows: open the `soft-robotics-actuator` folder, right-click → "Open in Terminal"
  OR open Command Prompt and cd into the folder
- Mac/Linux: open Terminal and cd into the folder

## Step 4 — Run these commands one by one

```bash
# Initialise git inside the folder
git init

# Stage all files
git add .

# First commit
git commit -m "feat: initial commit — full project structure, firmware, and docs"

# Link to your GitHub repo (replace YOUR_USERNAME)
git remote add origin https://github.com/YOUR_USERNAME/soft-robotics-actuator.git

# Push to GitHub
git branch -M main
git push -u origin main
```

## Step 5 — Add topics to your repo
On GitHub repo page → click the gear icon next to "About" → add topics:
`arduino`, `soft-robotics`, `solenoid-valve`, `embedded-c`, `pid-control`,
`pneumatics`, `bio-inspired`

## Step 6 — Future commits (as you build the project)

```bash
# After adding your schematic PDF
git add hardware/schematic.pdf
git commit -m "docs: add circuit schematic"

# After adding STL files
git add hardware/mould_design/
git commit -m "feat: add PneuNet mould STL files"

# After adding photos / GIF
git add docs/images/
git commit -m "docs: add assembly photos and demo GIF"

# After tuning PID
git add firmware/main.ino
git commit -m "tune: adjust PID gains Kp=2.5 Ki=0.4 for stable hold"

# Tag a release when first working prototype is done
git tag -a v1.0 -m "First working actuator with closed-loop pressure control"
git push origin main --tags
```

## Things to add LATER (not now — build them as you go)
- [ ] `hardware/schematic.pdf` — draw in KiCad or EasyEDA (free), export PDF
- [ ] `hardware/mould_design/top_mould.stl` — from your Fusion 360 design
- [ ] `hardware/mould_design/base_mould.stl`
- [ ] `docs/images/demo.gif` — record actuator bending, convert at ezgif.com
- [ ] `docs/images/circuit.jpg` — photo of your wired board
- [ ] Fill in Results table in README with your actual measured values
