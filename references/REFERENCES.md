# References & Attribution — 2WD Wi-Fi Robot Car

All source code and web UI files in this repository are **newly written clean-room implementations** under the MIT License. No code was copied from unlicensed repositories.

## External Libraries (Not Bundled — Installed via Manager)
| Library | Author / Repo | License | Purpose |
|---|---|---|---|
| `arduinoWebSockets` | `Links2004/arduinoWebSockets` (https://github.com/Links2004/arduinoWebSockets) | LGPL-2.1 | Real-time WebSocket communication on ESP32 |
| `arduino-esp32` (`WiFi`, `WebServer`) | Espressif Systems | LGPL-2.1 | ESP32 Arduino core, Wi-Fi AP/STA, HTTP server |

## Open-Source Reference Projects Consulted (For Engineering Comparison)
| Repository | URL | License | Notes / Reusability |
|---|---|---|---|
| `wasim-shakir5/ESP32_TB6612FNG_Web_Controlled_Car` | https://github.com/wasim-shakir5/ESP32_TB6612FNG_Web_Controlled_Car | None declared | Hardware reference in local workspace (`TB6612FNG` + `NodeMCU-32S` 2WD layout). Clean-room rewrite; no code copied. |
| `AyushVerma17/ESP32_WebSocket_RC_Car` | https://github.com/AyushVerma17/ESP32_WebSocket_RC_Car | MIT | Architectural comparison for L298N WebSocket port 81 browser controls. |
| `701lab/ESP32-robot-car-controller` | https://github.com/701lab/ESP32-robot-car-controller | MIT | Reference for responsive AP-mode web dashboard design. |
| `ESP32-Wifi-Smart-Car-main` (Jaival Soni, local workspace) | Local workspace archive | MIT (2025) | Compared HTTP STA approach vs. WebSocket AP + watchdog failsafe. |

*(All URLs above were verified via web search or exist directly in the local workspace.)*
