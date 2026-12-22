# Test Plan & Results — 2WD Wi-Fi Robot Car

> **Honesty Statement:**  
> No Arduino/ESP32 compiler (`arduino-cli`, PlatformIO, `g++`) or physical robot hardware is available in this environment. Firmware compilation is explicitly marked **UNCOMPILED**, and physical hardware tests are marked **PENDING HARDWARE**. Only checks actually executed are marked **PASS**.

## Executed Test Results

| Test ID | Description | Expected Result | Actual Result | Status | Method | Notes |
|---|---|---|---|---|---|---|
| SW-01 | Firmware structure & header-guard check | Valid `.ino` folder match, balanced braces, no pin conflicts | Checked 37 C++/ino/h files & 29 pin defs across 3 repos — 0 errors | **PASS** | Static code review | Verified via Python validator |
| SW-02 | Web UI JavaScript syntax validation | Zero syntax errors in embedded & standalone JS | `node --check` passed on `web_ui.h` & `web-interface/index.html` (0 errors) | **PASS** | Software syntax check | Verified with Node v22.24.0 |
| SW-03 | Motor ramping & stiction logic | Smooth accel/decel within `MAX_SPEED_PERCENT`, `0` output when stopped | 6/6 tests passed in `tests/test_logic.py` (0.002s) | **PASS** | Software simulation | Mirrors `motor_controller.cpp` |
| SW-04 | Watchdog & E-STOP state machine | Blocks motion at boot, latches E-STOP, halts on timeout/disconnect | Verified in `tests/test_logic.py` (`test_estop_latch_and_reset`, `test_watchdog_timeout_and_disconnect`) | **PASS** | Software simulation | Mirrors `safety_manager.cpp` |
| CMP-01 | ESP32 Arduino IDE / PlatformIO compile | Clean build with zero errors | Not executed | **UNCOMPILED** | Compiler | `arduino-cli`/`pio` not installed |
| SIM-01 | Proteus Stage A Arduino Uno motor sim | Motors spin F/B/L/R/S/E/X per serial input | Not executed | **NOT RUN** | Proteus simulation | See `simulation/proteus/README.md` |

## Physical Hardware Verification Checklist (Run After Flashing)

| Test ID | Test Description | Expected Result | Actual Result | Status | Method | Notes |
|---|---|---|---|---|---|---|
| HW-01 | Boot safety test (wheels lifted) | Motors stay stopped on power-up & Wi-Fi init | — | PENDING | Physical hardware | Verify `STBY` & PWM low at boot |
| HW-02 | Wi-Fi AP & mobile UI load | `2WD-WiFi-Robot` appears; `http://192.168.4.1` loads | — | PENDING | Physical hardware | Status badge turns `CONNECTED` |
| HW-03 | Forward / Reverse / Left / Right / Stop | Correct wheel rotation; release stops motors | — | PENDING | Physical hardware | Adjust invert flags if reversed |
| HW-04 | Speed slider (10%–90%) | Noticeable proportional wheel speed change | — | PENDING | Physical hardware | Confirm cap at `MAX_SPEED_PERCENT` |
| HW-05 | Independent L/R slider & calibration | Each wheel moves independently; trim straightens run | — | PENDING | Physical hardware | Save final trims in `config.h` |
| HW-06 | Connection loss failsafe | Turn phone Wi-Fi off while driving → motors stop < 0.7 s | — | PENDING | Physical hardware | Check Serial for `CLIENT_DISCONNECTED` / `CMD_TIMEOUT` |
| HW-07 | Latched Emergency Stop | Pressing `EMERGENCY STOP` halts instantly; ignores drive until `RESET` | — | PENDING | Physical hardware | LED blinks rapidly (150 ms) |
| HW-08 | Optional STA Wi-Fi mode | Connects to router; falls back to AP on failure | — | PENDING | Physical hardware | Check IP in Serial Monitor |
