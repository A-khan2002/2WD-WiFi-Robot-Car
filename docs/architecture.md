# Software & System Architecture — 2WD Wi-Fi Robot Car

## Module Separation

| File | Responsibility |
|---|---|
| `WiFi_Robot_Car_2WD.ino` | Entry point: initializes hardware, safety, state, Wi-Fi, runs non-blocking `loop()` |
| `config.h` / `config.example.h` | Driver selection (`TB6612FNG`/`L298N`), pins, PWM, speed caps, calibration, failsafe, Wi-Fi |
| `motor_controller.h/.cpp` | Dual H-bridge control, Core 2.x/3.x PWM compatibility, stiction offset, direction invert, trim, smooth ramping |
| `safety_manager.h/.cpp` | Latched Emergency Stop (`ESTOP`/`RESET`) and communication-loss watchdog timer |
| `robot_state.h/.cpp` | Parses commands (`FWD`, `REV`, `LEFT`, `RIGHT`, `STOP`, `LR:l,r`, `SPEED:n`, `CAL:...`, `PING`, `ESTOP`, `RESET`), builds JSON telemetry |
| `wifi_comms.h/.cpp` | AP + optional STA Wi-Fi with automatic AP fallback, HTTP server (`/` and `/status`), WebSocket server (`:81`) |
| `web_ui.h` | Responsive mobile-first browser UI stored in flash (`PROGMEM`) |
| `logger.h/.cpp` | Structured timestamped serial diagnostics |

## Data & Safety Flow

```text
Mobile Browser ──(Wi-Fi AP or STA)──> WebSocket (:81)
                                          │
                                          ▼
                                 RobotStateManager
                                   │            │
                                   ▼            ▼
                             SafetyManager   MotorController (20 ms ramp)
                             (E-STOP &       (TB6612FNG / L298N)
                              600 ms WDT)       │
                                                ▼
                                         Left / Right DC Motors
```

## Non-Blocking Design & Boot Safety
- `loop()` contains zero blocking `delay()` calls.
- `MotorController::begin()` keeps `STBY = LOW` (on TB6612FNG) and all PWM/direction pins `LOW` before enabling the driver.
- `SafetyManager` blocks motion until a valid WebSocket command arrives.
