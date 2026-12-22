# Setup, Compilation & Upload Guide — 2WD Wi-Fi Robot Car

## Option A: Arduino IDE (Recommended for Beginners)

1. Install **Arduino IDE 2.x** (free & open source).
2. Add ESP32 board manager URL in **File → Preferences**:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Open **Boards Manager**, search **esp32** by Espressif Systems, and install (Core 2.x or 3.x both supported).
4. Open **Library Manager**, search **WebSockets** by Markus Sattler (`links2004/WebSockets`), and install.
5. Open `firmware/WiFi_Robot_Car_2WD/WiFi_Robot_Car_2WD.ino`.
6. Review `config.h`:
   - Choose `MOTOR_DRIVER_TB6612FNG` or `MOTOR_DRIVER_L298N`.
   - Set `WIFI_AP_PASSWORD` (empty `""` for open lab AP, or ≥ 8 characters for WPA2).
   - Optionally enable `WIFI_ENABLE_STA` and fill local credentials (do NOT commit them).
7. Select **Tools → Board → NodeMCU-32S** (or **ESP32 Dev Module**) and the USB COM port.
8. Click **Verify** (compile) and **Upload**.
9. Open **Serial Monitor** at `115200` baud to verify boot logs and active IP address.

## Option B: PlatformIO (VS Code)

1. Open the repository root (`2WD-WiFi-Robot-Car/`) in VS Code with the PlatformIO extension.
2. PlatformIO reads `platformio.ini` (`src_dir = firmware/WiFi_Robot_Car_2WD`) and installs `links2004/WebSockets` automatically.
3. Build: `pio run -e nodemcu-32s`
4. Upload: `pio run -e nodemcu-32s -t upload`
5. Monitor: `pio device monitor -b 115200`

## Connecting From Your Phone
1. Join Wi-Fi SSID `2WD-WiFi-Robot` (AP mode default).
2. Open browser and navigate to `http://192.168.4.1`.
3. Hold directional buttons to drive; release stops safely.
