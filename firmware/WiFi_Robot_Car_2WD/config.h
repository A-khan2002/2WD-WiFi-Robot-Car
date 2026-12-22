#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

// =============================================================================
// 2WD Wi-Fi Robot Car — Hardware & Behavior Configuration
// =============================================================================
// Edit this file before flashing to match your physical robot wiring.
// Never commit real Wi-Fi passwords to a public repository.
// See config.example.h for a clean template.
// =============================================================================

// -----------------------------------------------------------------------------
// 1. Motor Driver Selection
// -----------------------------------------------------------------------------
// Supported drivers:
//   MOTOR_DRIVER_TB6612FNG  (default; matches 2WD acrylic reference build)
//   MOTOR_DRIVER_L298N      (also compatible with L293D H-bridge modules)
#define MOTOR_DRIVER_TB6612FNG 1
#define MOTOR_DRIVER_L298N     2

#define MOTOR_DRIVER_TYPE MOTOR_DRIVER_TB6612FNG

// -----------------------------------------------------------------------------
// 2. ESP32 Pin Mapping (NodeMCU-32S / ESP32 DevKit V1)
// -----------------------------------------------------------------------------
#if MOTOR_DRIVER_TYPE == MOTOR_DRIVER_TB6612FNG
  // Left Motor (Channel A)
  static constexpr uint8_t PIN_MOTOR_LEFT_PWM  = 25;  // PWMA
  static constexpr uint8_t PIN_MOTOR_LEFT_IN1  = 26;  // AIN1
  static constexpr uint8_t PIN_MOTOR_LEFT_IN2  = 27;  // AIN2

  // Right Motor (Channel B)
  static constexpr uint8_t PIN_MOTOR_RIGHT_PWM = 14;  // PWMB
  static constexpr uint8_t PIN_MOTOR_RIGHT_IN1 = 32;  // BIN1
  static constexpr uint8_t PIN_MOTOR_RIGHT_IN2 = 33;  // BIN2

  // Driver Standby (HIGH = active, LOW = low-power coast)
  static constexpr uint8_t PIN_MOTOR_STBY      = 13;  // STBY
#elif MOTOR_DRIVER_TYPE == MOTOR_DRIVER_L298N
  // Left Motor (Channel A)
  static constexpr uint8_t PIN_MOTOR_LEFT_PWM  = 25;  // ENA (remove jumper for PWM)
  static constexpr uint8_t PIN_MOTOR_LEFT_IN1  = 26;  // IN1
  static constexpr uint8_t PIN_MOTOR_LEFT_IN2  = 27;  // IN2

  // Right Motor (Channel B)
  static constexpr uint8_t PIN_MOTOR_RIGHT_PWM = 14;  // ENB (remove jumper for PWM)
  static constexpr uint8_t PIN_MOTOR_RIGHT_IN1 = 32;  // IN3
  static constexpr uint8_t PIN_MOTOR_RIGHT_IN2 = 33;  // IN4

  static constexpr uint8_t PIN_MOTOR_STBY      = 255; // Unused on L298N/L293D
#else
  #error "Unsupported MOTOR_DRIVER_TYPE selected in config.h"
#endif

// Optional onboard status LED (GPIO 2 on most ESP32 DevKit / NodeMCU-32S)
static constexpr uint8_t PIN_STATUS_LED = 2;

// -----------------------------------------------------------------------------
// 3. PWM Configuration
// -----------------------------------------------------------------------------
static constexpr uint32_t PWM_FREQ_HZ       = 20000; // 20 kHz (above audible whine)
static constexpr uint8_t  PWM_RESOLUTION    = 8;     // 0..255 duty cycle
static constexpr uint8_t  PWM_CHANNEL_LEFT  = 0;     // Used on ESP32 Arduino Core 2.x
static constexpr uint8_t  PWM_CHANNEL_RIGHT = 1;     // Used on ESP32 Arduino Core 2.x

// -----------------------------------------------------------------------------
// 4. Motor Calibration & Speed Limits
// -----------------------------------------------------------------------------
// Set true if a wheel spins backward when commanded forward.
static constexpr bool INVERT_LEFT_MOTOR  = false;
static constexpr bool INVERT_RIGHT_MOTOR = false;

// Trim multipliers (0.50f .. 1.00f) to keep straight driving balanced.
static constexpr float LEFT_MOTOR_TRIM   = 1.00f;
static constexpr float RIGHT_MOTOR_TRIM  = 1.00f;

// Hard safety cap on maximum allowed speed (10 .. 100%).
static constexpr uint8_t MAX_SPEED_PERCENT     = 90;
// Default UI speed percentage at boot (10 .. MAX_SPEED_PERCENT).
static constexpr uint8_t DEFAULT_SPEED_PERCENT = 60;
// Minimum PWM duty cycle (0..255) to overcome DC geared motor stiction.
static constexpr uint8_t MIN_EFFECTIVE_PWM     = 55;

// Smooth acceleration / deceleration ramping
static constexpr uint16_t RAMP_UPDATE_INTERVAL_MS = 20;   // Update every 20 ms
static constexpr float    RAMP_ACCEL_STEP_PER_S   = 250.0f; // %/s ramp up (0->100 in 0.4 s)
static constexpr float    RAMP_DECEL_STEP_PER_S   = 450.0f; // %/s ramp down (faster stop)

// -----------------------------------------------------------------------------
// 5. Safety & Communication Failsafe
// -----------------------------------------------------------------------------
// Automatic motor stop if no valid command or heartbeat arrives within timeout.
static constexpr uint32_t CMD_WATCHDOG_TIMEOUT_MS = 600;
// Telemetry broadcast interval to connected WebSocket clients.
static constexpr uint32_t TELEMETRY_INTERVAL_MS   = 250;
// Serial baud rate for diagnostics and calibration logs.
static constexpr uint32_t SERIAL_BAUD_RATE        = 115200;

// -----------------------------------------------------------------------------
// 6. Wi-Fi Configuration (AP Mode + Optional STA Mode)
// -----------------------------------------------------------------------------
// AP mode SSID (always starts if STA is disabled or fails to connect).
static constexpr const char* WIFI_AP_SSID     = "2WD-WiFi-Robot";
// Leave empty ("") for an open lab network, OR set a strong >= 8-char password
// locally BEFORE flashing (do not commit personal passwords).
static constexpr const char* WIFI_AP_PASSWORD = "";
static constexpr uint8_t     WIFI_AP_CHANNEL  = 1;
static constexpr uint8_t     WIFI_AP_MAX_CONN = 2;

// Optional Station (STA) mode to join an existing router/hotspot.
static constexpr bool        WIFI_ENABLE_STA       = false;
static constexpr const char* WIFI_STA_SSID         = "CHANGE_ME_WIFI_SSID";
static constexpr const char* WIFI_STA_PASSWORD     = "CHANGE_ME_WIFI_PASSWORD";
static constexpr uint32_t    WIFI_STA_TIMEOUT_MS   = 10000;

// Server ports
static constexpr uint16_t HTTP_SERVER_PORT = 80;
static constexpr uint16_t WS_SERVER_PORT   = 81;

// Debug logging toggle
static constexpr bool ENABLE_DEBUG_SERIAL = true;

#endif // CONFIG_H
