# Calibration & Troubleshooting — 2WD Wi-Fi Robot Car

## Motor Direction & Straight-Line Calibration
1. Lift the wheels off the ground.
2. Open the mobile interface → expand **Independent Motor Test & Calibration**.
3. Push **Left Motor** slider positive:
   - If the left wheel spins backward, check **Invert Left** (or swap motor leads on `AO1`/`AO2`).
4. Push **Right Motor** slider positive:
   - If the right wheel spins backward, check **Invert Right** (or swap motor leads on `BO1`/`BO2`).
5. Place the robot on a flat floor and drive forward at 60%:
   - If it drifts **right**, slightly lower `Trim L` (e.g., `0.94`).
   - If it drifts **left**, slightly lower `Trim R` (e.g., `0.94`).
6. Click **Apply Calibration** to test live, then copy final values into `config.h` for persistence across reboots.

## Troubleshooting

| Symptom | Likely Cause | Fix |
|---|---|---|
| Browser says `DISCONNECTED` | Phone dropped AP or wrong IP | Reconnect to `2WD-WiFi-Robot` and open `http://192.168.4.1` (use `http://`, not `https://`) |
| Robot moves for 0.6 s then stops | Watchdog timeout (`CMD_TIMEOUT`) | Browser tab throttled or weak Wi-Fi; keep tab foregrounded |
| ESP32 reboots when motors start | Battery voltage sag / missing decoupling cap | Use fresh/charged 2S pack + 5 V buck + `470 µF` cap across `VM`/`GND` |
| One motor hums at low speed | PWM below motor stiction threshold | Increase `MIN_EFFECTIVE_PWM` in `config.h` (e.g., 55 → 75) |
| Motors don't move at all on L298N | `ENA`/`ENB` jumpers still installed or no common GND | Remove jumpers, connect `ENA`/`ENB` to GPIO 25/14, tie all GNDs |
| E-STOP won't release | Latched safety state | Click **RESET** in the mobile UI (or power-cycle) |
