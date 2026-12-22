/*
 * 2WD Wi-Fi Robot Car — Reconstructed & Improved Firmware
 * Target Board : ESP32 (NodeMCU-32S / ESP32 DevKit V1)
 * Motor Driver : TB6612FNG (default) or L298N / L293D (via config.h)
 * License      : MIT License (clean-room implementation)
 *
 * Open this folder directly in Arduino IDE, or build via PlatformIO using
 * the platformio.ini file at the repository root.
 */

#include "config.h"
#include "logger.h"
#include "motor_controller.h"
#include "safety_manager.h"
#include "robot_state.h"
#include "wifi_comms.h"

MotorController   g_motors;
SafetyManager     g_safety;
RobotStateManager g_state(g_motors, g_safety);
WiFiComms         g_comms(g_state);

static uint32_t g_lastLedBlinkMs = 0;
static bool     g_ledState = false;

static void updateStatusLed() {
    const uint32_t interval = g_safety.isEmergencyStopped() ? 150 : 750;
    if ((millis() - g_lastLedBlinkMs) >= interval) {
        g_lastLedBlinkMs = millis();
        g_ledState = !g_ledState;
        digitalWrite(PIN_STATUS_LED, g_ledState ? HIGH : LOW);
    }
}

void setup() {
    Logger::begin();
    delay(200);
    Logger::info("BOOT", "=== 2WD Wi-Fi Robot Car Starting ===");

    pinMode(PIN_STATUS_LED, OUTPUT);
    digitalWrite(PIN_STATUS_LED, LOW);

    // Motors strictly remain STOPPED during boot.
    g_motors.begin();
    g_safety.begin();
    g_state.begin();
    g_comms.begin();

    Logger::info("BOOT", "Startup complete. Motors are STOPPED until valid command.");
}

void loop() {
    g_comms.update();
    g_state.update();
    updateStatusLed();
}
