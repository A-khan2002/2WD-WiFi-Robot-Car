# Wiring & Power Safety Guide — 2WD Wi-Fi Robot Car

## 1. ESP32 ↔ TB6612FNG (Default: `MOTOR_DRIVER_TB6612FNG`)

| ESP32 Pin | TB6612FNG Pin | Signal | Notes |
|---|---|---|---|
| `GPIO 25` | `PWMA` | PWM Output | Left motor speed (20 kHz) |
| `GPIO 26` | `AIN1` | Digital Out | Left direction A |
| `GPIO 27` | `AIN2` | Digital Out | Left direction B |
| `GPIO 14` | `PWMB` | PWM Output | Right motor speed (20 kHz) |
| `GPIO 32` | `BIN1` | Digital Out | Right direction A |
| `GPIO 33` | `BIN2` | Digital Out | Right direction B |
| `GPIO 13` | `STBY` | Digital Out | Driver enable (LOW during init) |
| `3V3` | `VCC` | 3.3 V Logic | Logic supply ONLY |
| `GND` | `GND` | Ground | **Mandatory common ground** |
| — | `AO1` / `AO2` | Motor A | Left DC geared motor |
| — | `BO1` / `BO2` | Motor B | Right DC geared motor |
| — | `VM` | 5–9 V DC | From battery `+` via switch & fuse |

## 2. ESP32 ↔ L298N / L293D (`MOTOR_DRIVER_L298N`)

Remove the `ENA` and `ENB` shunt jumpers on an L298N board before connecting PWM pins!

| ESP32 Pin | L298N Pin | Notes |
|---|---|---|
| `GPIO 25` | `ENA` | Left PWM |
| `GPIO 26` | `IN1` | Left Dir A |
| `GPIO 27` | `IN2` | Left Dir B |
| `GPIO 14` | `ENB` | Right PWM |
| `GPIO 32` | `IN3` | Right Dir A |
| `GPIO 33` | `IN4` | Right Dir B |
| `GND` | `GND` | Tie to ESP32 GND & Battery `-` |

## 3. Power Architecture & Protection

```text
  Battery (+) ──[ 2A Fuse ]──[ Rocker Switch ]──┬──> TB6612FNG VM (or L298N +12V)
                                                │
                                                └──> (Optional) 5V Buck IN+ ──> ESP32 VIN/5V
                                                     (Do NOT connect >5V directly to 3V3!)

  Battery (-) ──┬──> TB6612FNG GND
                ├──> (Optional) 5V Buck GND
                └──> ESP32 GND   (ALL GROUNDS TIED TOGETHER)
```

### Critical Safety Rules
1. **Common Ground:** Never skip the `ESP32 GND ↔ Driver GND ↔ Battery -` tie.
2. **Motor vs. Logic Power:** Keep high-current motor power (`VM`) separate from ESP32 `3V3`.
3. **Brownout Prevention:** Place a `470 µF` capacitor across `VM` and `GND` near the driver to absorb motor start/stall spikes.
4. **Current Limits:** Verify your TT motors' stall current does not exceed TB6612FNG's `1.2 A` continuous / `3.2 A` peak per channel.
5. **First Power-On:** Lift both wheels off the table before testing commands.
