# 2WD Wi-Fi Robot Car

Drive a two-wheel robot from your phone's browser. The ESP32 makes its own Wi-Fi network and serves the controls, so there is no app to install.

![2WD Wi-Fi Robot Car, labelled top-view illustration](assets/images/2wd-wifi-robot-car-illustration.png)

*Illustration of the parts and their approximate positions. It is not a photo of a built robot.*

**[Project website](https://a-khan2002.github.io/2WD-WiFi-Robot-Car/)** · **[Try the control page in your browser](https://a-khan2002.github.io/2WD-WiFi-Robot-Car/web-interface/)** (simulated values)

> **Status:** The control logic passes its Python tests (6 of 6). The ESP32 firmware has **not been compiled or run on a physical car** for this release, so build it, check it with the wheels lifted, and work through the hardware checklist first. See [test plan and results](docs/test-plan-and-results.md).

## Contents

- [Overview](#overview)
- [Features](#features)
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [Software and architecture](#software-and-architecture)
- [Installation and setup](#installation-and-setup)
- [Running the car](#running-the-car)
- [Simulation and tests](#simulation-and-tests)
- [Applications](#applications)
- [Limitations](#limitations)
- [Future improvements](#future-improvements)
- [References and licence](#references-and-licence)

## Overview

This firmware turns an ESP32 and a dual motor driver into a differential-drive car controlled over Wi-Fi. A web page on the board sends commands through a WebSocket. A safety layer stops the motors when the connection drops, when commands stop arriving, or when someone presses Emergency Stop.

## Features

- Press-and-hold driving: forward, reverse, left, right (also WASD and arrow keys on the robot's own page)
- Speed limit slider from 10% to 90%, and separate left / right motor control
- Smooth ramping: 250 %/s when speeding up, 450 %/s when slowing down
- Live calibration of motor direction and straight-line trim
- Latched Emergency Stop that stays active until Reset
- Motors stop on disconnect, or 600 ms after the last command
- Own access point at `http://192.168.4.1`, with optional router mode and fallback
- TB6612FNG by default, L298N / L293D selectable in `config.h`

## How it works

1. The ESP32 boots with both motors held stopped and starts the `2WD-WiFi-Robot` network.
2. The phone opens `http://192.168.4.1` and connects to the WebSocket on port 81.
3. While a button is held, the page repeats the command every 200 ms.
4. `RobotStateManager` turns the command into left and right speed targets.
5. `MotorController` ramps toward those targets every 20 ms and sets PWM and direction pins.
6. `SafetyManager` watches the time of the last command and cuts the motors after 600 ms of silence.

## Hardware

| Part | Qty |
|---|---|
| ESP32 board (NodeMCU-32S or DevKit V1) | 1 |
| TB6612FNG dual motor driver (or L298N / L293D) | 1 |
| 2WD acrylic chassis with caster | 1 |
| DC geared TT motor with wheel | 2 |
| 4 x AA holder, or 2S 18650 pack with BMS (recommended) | 1 |
| Power switch and 2 A fuse | 1 |

### Main connections

| ESP32 pin | Connects to | Purpose |
|---|---|---|
| GPIO 25 | PWMA | Left motor speed, 20 kHz PWM |
| GPIO 26 / 27 | AIN1 / AIN2 | Left motor direction |
| GPIO 14 | PWMB | Right motor speed, 20 kHz PWM |
| GPIO 32 / 33 | BIN1 / BIN2 | Right motor direction |
| GPIO 13 | STBY | Driver enable, LOW while booting |

All grounds must be connected together. Full details: [bill of materials](hardware/component-list/BOM.md) and [wiring guide](hardware/wiring/wiring-guide.md).

## Software and architecture

![System architecture: inputs, ESP32 firmware modules and outputs](assets/images/2wd-wifi-robot-car-architecture.svg)

| Module | Job |
|---|---|
| `WiFi_Robot_Car_2WD.ino` | Setup and non-blocking main loop |
| `config.h` | Pins, driver type, speed limits, Wi-Fi |
| `motor_controller` | H-bridge control, ramping, trim, inversion |
| `safety_manager` | Emergency Stop latch and watchdog |
| `robot_state` | Command parser and JSON telemetry |
| `wifi_comms` | Access point, router mode, HTTP, WebSocket |
| `web_ui.h` | Control page stored in flash |

The firmware is Arduino C++ for the ESP32 (core 2.x or 3.x) and uses the `links2004/WebSockets` library. The control page is plain HTML, CSS and JavaScript. More in [docs/architecture.md](docs/architecture.md).

```text
2WD-WiFi-Robot-Car/
├── firmware/WiFi_Robot_Car_2WD/   ESP32 firmware (Arduino IDE and PlatformIO)
├── web-interface/        control page with browser demo
├── hardware/             parts list and wiring
├── simulation/proteus/   Arduino Uno simulation sketch and guide
├── tests/                control-logic tests in Python
├── docs/                 architecture, setup, test results
├── assets/               images and website style
└── index.html            project website
```

## Installation and setup

1. Wire the car as described in the [wiring guide](hardware/wiring/wiring-guide.md).
2. Open `firmware/WiFi_Robot_Car_2WD/config.h`, choose the motor driver and set your own access-point password (at least 8 characters). Do not commit real passwords.
3. **PlatformIO:**

   ```bash
   pio run -e nodemcu-32s -t upload
   pio device monitor -b 115200
   ```

   **Arduino IDE:** install the Espressif ESP32 boards package and the **WebSockets** library by Markus Sattler, then open `firmware/WiFi_Robot_Car_2WD/WiFi_Robot_Car_2WD.ino`.

Step-by-step instructions: [docs/setup-guide.md](docs/setup-guide.md).

## Running the car

1. Lift both wheels off the table for the first test.
2. Join the Wi-Fi network `2WD-WiFi-Robot` and open `http://192.168.4.1` (not `https`).
3. Test Emergency Stop and Reset first, then each direction.
4. Put the car on an open floor.

- [Calibration and troubleshooting](docs/calibration-and-troubleshooting.md)
- [Build verification log](docs/build-verification-log.md)

## Simulation and tests

```bash
python tests/test_logic.py
```

The 6 tests mirror the control logic in Python. They do not compile or run the C++ firmware. For a circuit simulation, `simulation/proteus/arduino_motor_sim/` contains an Arduino Uno sketch, because Proteus cannot simulate ESP32 Wi-Fi. See the [simulation guide](simulation/proteus/README.md).

## Applications

- Teaching differential drive and PWM motor control
- Learning WebSocket communication on the ESP32
- A base platform for adding sensors

## Limitations

- No sensors: the car does not see obstacles.
- The access point is open by default. Set a password of at least 8 characters in `config.h` before using it around other people.
- Calibration from the web page is lost at power-off. Copy the final values into `config.h`.
- The firmware is not compiled or hardware-tested yet.

## Future improvements

- Save calibration in flash with `Preferences`
- 2S battery pack with a 5 V buck converter for untethered use
- Battery voltage in the telemetry

## References and licence

The code in this repository is licensed under the [MIT License](LICENSE). External libraries keep their own licences. Projects that were consulted are listed in [references/REFERENCES.md](references/REFERENCES.md); no code or images were copied from them.

Related: [2WD Autonomous Robot Car](https://github.com/A-khan2002/2WD-Autonomous-Robot-Car) · [2WD Competition Robot Car](https://github.com/A-khan2002/2WD-Competition-Robot-Car) · [Embedded projects collection](https://github.com/A-khan2002/projects)
