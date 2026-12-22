# Proteus Simulation Guide — 2WD Wi-Fi Robot Car

> **Honest Limitation Notice:**  
> Standard Proteus libraries do **not** include a functional ESP32 radio, Wi-Fi AP/STA stack, or WebSocket server model. Therefore, **no fake `.pdsprj` file is provided**. Verification is split into three honest stages:
>
> - **Stage A (Proteus):** Arduino Uno (`ATmega328P`) + `L293D` / `L298N` + 2× DC motors + Virtual Terminal (`arduino_motor_sim.ino`).
> - **Stage B (Physical Hardware):** Real ESP32 Wi-Fi, WebSocket, watchdog, and ramping test.
> - **Stage C (Software Logic Tests):** Automated Python control-logic tests (`tests/test_logic.py`) and JS syntax check.

---

## 1. Proteus Component List (Stage A)

| Proteus Part Name | Qty | Notes |
|---|---:|---|
| `ARDUINO UNO R3` (third-party library) or `ATMEGA328P` | 1 | Loads `.hex` compiled from `arduino_motor_sim.ino` |
| `L293D` (native) or `L298` (with freewheeling diodes) | 1 | `L293D` is built into Proteus with internal clamp diodes |
| `MOTOR-DC` (animated DC motor) | 2 | Set nominal voltage to `6V` |
| `VIRTUAL TERMINAL` | 1 | Connect RXD/TXD crossed for serial commands (`9600` baud) |
| `POWER` / `GROUND` terminals | — | Separate `5V` logic and `6V–9V` motor supply with common GND |

---

## 2. Circuit Connection Table (Stage A — Arduino Uno + L293D)

| Arduino Uno Pin | L293D Pin | Function |
|---|---|---|
| `D5` (PWM) | `EN1` (Pin 1) | Left motor PWM speed |
| `D7` | `IN1` (Pin 2) | Left motor direction A |
| `D8` | `IN2` (Pin 7) | Left motor direction B |
| `D6` (PWM) | `EN2` (Pin 9) | Right motor PWM speed |
| `D9` | `IN3` (Pin 10) | Right motor direction A |
| `D10` | `IN4` (Pin 15) | Right motor direction B |
| `D0 (RX)` | Virtual Terminal `TXD` | Receive commands |
| `D1 (TX)` | Virtual Terminal `RXD` | Debug status replies |
| `+5V` | `VSS` (Pin 16) | Logic power rail |
| Motor `+6V` | `VS` (Pin 8) | Motor power rail |
| `GND` | Pins `4, 5, 12, 13` | Common ground (logic + motor) |
| — | `OUT1`/`OUT2` (Pins 3, 6) | Left `MOTOR-DC` |
| — | `OUT3`/`OUT4` (Pins 11, 14) | Right `MOTOR-DC` |

---

## 3. Setup & Firmware Loading

1. Open `simulation/proteus/arduino_motor_sim/arduino_motor_sim.ino` in Arduino IDE.
2. Select **Board: Arduino Uno**.
3. Run **Sketch → Export Compiled Binary** to generate the `.hex` file.
4. In Proteus, double-click the Arduino Uno → **Program File** → select the exported `.hex` file.
5. Set Clock Frequency to `16MHz`.
6. Open the **Virtual Terminal** settings: `9600` baud, 8-N-1.
7. Press **Play**. Verify the terminal prints: `2WD Motor Sim Ready [F/B/L/R/S/E/X/V0..9]`.

---

## 4. Test Scenarios & Expected Behavior

| Step | Terminal Input | Expected Motor Behavior | Expected Terminal Output |
|---|---|---|---|
| 1 | *(Boot)* | Both motors stationary (`0` RPM) | `2WD Motor Sim Ready...` |
| 2 | `F` | Both motors rotate forward | `STATE=FORWARD` |
| 3 | `B` | Both motors rotate reverse | `STATE=REVERSE` |
| 4 | `L` | Left reverses, right forwards | `STATE=LEFT` |
| 5 | `R` | Left forwards, right reverses | `STATE=RIGHT` |
| 6 | `V9` then `F` | Faster forward rotation | `PWM=255`, `STATE=FORWARD` |
| 7 | `V1` then `F` | Slow forward rotation | `PWM=63`, `STATE=FORWARD` |
| 8 | `E` | Immediate stop (latched) | `STATE=ESTOP` |
| 9 | `F` *(while E-STOP)* | Remains stopped | `BLOCKED: ESTOP ACTIVE` |
| 10 | `X` then `S` | E-STOP cleared, stays stopped | `STATE=STOPPED (ESTOP CLEARED)` |

---

## 5. Troubleshooting

- **Motors don't spin:** Confirm `VS` (Pin 8) has `+6V`, `EN1`/`EN2` are connected, and all GND pins are tied together.
- **Garbage text in Virtual Terminal:** Match baud rate (`9600`) and ensure Arduino clock is `16MHz`.
- **No `ARDUINO UNO` part in Proteus:** Use a bare `ATMEGA328P` or install a verified third-party Arduino library for Proteus.
