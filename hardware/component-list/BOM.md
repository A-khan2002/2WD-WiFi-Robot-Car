# Bill of Materials — 2WD Wi-Fi Robot Car

## 1. Core Hardware (Matches Workspace 2WD Reference Build)

| Item | Component | Qty | Voltage / Rating | Purpose | Notes |
|---|---|---:|---|---|---|
| 1 | 2WD Acrylic Chassis Kit (with caster) | 1 | — | Structural frame | Reference photo shows clear acrylic plate |
| 2 | Yellow DC Geared TT Motors + Wheels | 2 | 3 V–6 V DC (typical) | Differential drive | Confirm stall current on your exact units |
| 3 | ESP32 Dev Board (`NodeMCU-32S` / `DevKit V1`) | 1 | 3.3 V logic (5 V USB/VIN) | Wi-Fi + control MCU | 30-pin form factor visible in reference photo |
| 4 | `TB6612FNG` Dual H-Bridge (`HW-166`) | 1 | VM: 4.5–13.5 V, 1.2 A cont / 3.2 A peak | Motor driver | Default in `config.h` (low voltage drop) |
| 5 | Power Switch (SPST Rocker, I/O) | 1 | ≥ 3 A DC | Main battery cutoff | Always switch off before wiring |
| 6 | Battery Holder (4× AA) + Cells | 1 | ~4.8 V NiMH / ~6.0 V alkaline | Motor supply | Replaceable with 2S 18650 pack (recommended) |
| 7 | Breadboard + Jumper Wires | 1 set | — | Prototyping | Replace with soldered shield for permanence |
| 8 | Micro-USB / USB-C Cable | 1 | 5 V | Programming & dev power | Required for initial upload & Serial Monitor |

## 2. Alternative Motor Driver Option

| Component | Qty | Notes |
|---|---:|---|
| `L298N` or `L293D` Module | 1 | Set `MOTOR_DRIVER_TYPE MOTOR_DRIVER_L298N` in `config.h`; remove ENA/ENB jumpers for PWM speed control. Expect ~1.8–2.5 V internal voltage drop. |

## 3. Recommended Safety & Power Upgrades (Not Required for Bench Test)

- 2× 18650 Li-Ion cells (2S, 7.4 V) in protected holder with BMS
- 5 V / 3 A buck converter (e.g., `MP1584` or `LM2596`) for untethered ESP32 power via `VIN`/`5V`
- Inline 2 A–3 A slow-blow fuse on battery positive lead
- 470 µF electrolytic + 100 nF ceramic decoupling capacitor across motor driver `VM`/`GND`
