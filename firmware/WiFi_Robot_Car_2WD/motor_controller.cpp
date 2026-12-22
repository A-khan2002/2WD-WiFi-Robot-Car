#include "motor_controller.h"
#include "logger.h"
#include <math.h>

#if defined(ESP32)
  #include <esp_arduino_version.h>
#endif

static float clampFloat(float value, float minVal, float maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

MotorController::MotorController()
    : _currentLeft(0.0f),
      _currentRight(0.0f),
      _targetLeft(0.0f),
      _targetRight(0.0f),
      _maxSpeedPercent(MAX_SPEED_PERCENT),
      _invertLeft(INVERT_LEFT_MOTOR),
      _invertRight(INVERT_RIGHT_MOTOR),
      _trimLeft(LEFT_MOTOR_TRIM),
      _trimRight(RIGHT_MOTOR_TRIM),
      _lastRampMs(0) {}

void MotorController::begin() {
    pinMode(PIN_MOTOR_LEFT_IN1, OUTPUT);
    pinMode(PIN_MOTOR_LEFT_IN2, OUTPUT);
    pinMode(PIN_MOTOR_RIGHT_IN1, OUTPUT);
    pinMode(PIN_MOTOR_RIGHT_IN2, OUTPUT);

    if (PIN_MOTOR_STBY != 255) {
        pinMode(PIN_MOTOR_STBY, OUTPUT);
        digitalWrite(PIN_MOTOR_STBY, LOW); // Keep disabled during init
    }

#if defined(ESP32)
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(PIN_MOTOR_LEFT_PWM, PWM_FREQ_HZ, PWM_RESOLUTION);
    ledcAttach(PIN_MOTOR_RIGHT_PWM, PWM_FREQ_HZ, PWM_RESOLUTION);
  #else
    ledcSetup(PWM_CHANNEL_LEFT, PWM_FREQ_HZ, PWM_RESOLUTION);
    ledcAttachPin(PIN_MOTOR_LEFT_PWM, PWM_CHANNEL_LEFT);
    ledcSetup(PWM_CHANNEL_RIGHT, PWM_FREQ_HZ, PWM_RESOLUTION);
    ledcAttachPin(PIN_MOTOR_RIGHT_PWM, PWM_CHANNEL_RIGHT);
  #endif
#else
    pinMode(PIN_MOTOR_LEFT_PWM, OUTPUT);
    pinMode(PIN_MOTOR_RIGHT_PWM, OUTPUT);
#endif

    // Ensure motors remain completely stopped at startup.
    emergencyStopImmediate();

    if (PIN_MOTOR_STBY != 255) {
        digitalWrite(PIN_MOTOR_STBY, HIGH);
    }

    _lastRampMs = millis();
    Logger::info("MOTOR", "Initialized (motors STOPPED)");
}

void MotorController::setMaxSpeedPercent(uint8_t maxPercent) {
    if (maxPercent < 10) maxPercent = 10;
    if (maxPercent > 100) maxPercent = 100;
    _maxSpeedPercent = maxPercent;
}

void MotorController::setInvert(bool invertLeft, bool invertRight) {
    _invertLeft = invertLeft;
    _invertRight = invertRight;
}

void MotorController::setTrim(float leftTrim, float rightTrim) {
    _trimLeft  = clampFloat(leftTrim, 0.50f, 1.00f);
    _trimRight = clampFloat(rightTrim, 0.50f, 1.00f);
}

void MotorController::setTarget(float leftPercent, float rightPercent) {
    const float limit = static_cast<float>(_maxSpeedPercent);
    _targetLeft  = clampFloat(leftPercent,  -limit, limit);
    _targetRight = clampFloat(rightPercent, -limit, limit);
}

void MotorController::setTargetImmediate(float leftPercent, float rightPercent) {
    setTarget(leftPercent, rightPercent);
    _currentLeft  = _targetLeft;
    _currentRight = _targetRight;
    applyMotorHardware(PIN_MOTOR_LEFT_IN1, PIN_MOTOR_LEFT_IN2,
                       PIN_MOTOR_LEFT_PWM, PWM_CHANNEL_LEFT,
                       _currentLeft, _invertLeft, _trimLeft);
    applyMotorHardware(PIN_MOTOR_RIGHT_IN1, PIN_MOTOR_RIGHT_IN2,
                       PIN_MOTOR_RIGHT_PWM, PWM_CHANNEL_RIGHT,
                       _currentRight, _invertRight, _trimRight);
}

void MotorController::stopSmooth() {
    _targetLeft  = 0.0f;
    _targetRight = 0.0f;
}

void MotorController::emergencyStopImmediate() {
    _targetLeft   = 0.0f;
    _targetRight  = 0.0f;
    _currentLeft  = 0.0f;
    _currentRight = 0.0f;

    digitalWrite(PIN_MOTOR_LEFT_IN1, LOW);
    digitalWrite(PIN_MOTOR_LEFT_IN2, LOW);
    digitalWrite(PIN_MOTOR_RIGHT_IN1, LOW);
    digitalWrite(PIN_MOTOR_RIGHT_IN2, LOW);
    writePwm(PIN_MOTOR_LEFT_PWM, PWM_CHANNEL_LEFT, 0);
    writePwm(PIN_MOTOR_RIGHT_PWM, PWM_CHANNEL_RIGHT, 0);
}

void MotorController::update() {
    const uint32_t now = millis();
    const uint32_t elapsedMs = now - _lastRampMs;
    if (elapsedMs < RAMP_UPDATE_INTERVAL_MS) {
        return;
    }

    const float dtSec = static_cast<float>(elapsedMs) / 1000.0f;
    _lastRampMs = now;

    _currentLeft  = stepToward(_currentLeft,  _targetLeft,  dtSec);
    _currentRight = stepToward(_currentRight, _targetRight, dtSec);

    applyMotorHardware(PIN_MOTOR_LEFT_IN1, PIN_MOTOR_LEFT_IN2,
                       PIN_MOTOR_LEFT_PWM, PWM_CHANNEL_LEFT,
                       _currentLeft, _invertLeft, _trimLeft);
    applyMotorHardware(PIN_MOTOR_RIGHT_IN1, PIN_MOTOR_RIGHT_IN2,
                       PIN_MOTOR_RIGHT_PWM, PWM_CHANNEL_RIGHT,
                       _currentRight, _invertRight, _trimRight);
}

float MotorController::stepToward(float current, float target, float dtSec) const {
    const float diff = target - current;
    if (fabsf(diff) < 0.5f) {
        return target;
    }

    // Decelerate faster when reducing magnitude or reversing sign.
    const bool decelerating = (fabsf(target) < fabsf(current)) || (current * target < 0.0f);
    const float rate = decelerating ? RAMP_DECEL_STEP_PER_S : RAMP_ACCEL_STEP_PER_S;
    const float maxStep = rate * dtSec;

    if (fabsf(diff) <= maxStep) {
        return target;
    }
    return current + (diff > 0.0f ? maxStep : -maxStep);
}

uint8_t MotorController::percentToPwm(float absPercent) const {
    if (absPercent < 1.0f) {
        return 0;
    }
    const float clamped = clampFloat(absPercent, 0.0f, 100.0f);
    const float scaled = MIN_EFFECTIVE_PWM +
                         ((255.0f - MIN_EFFECTIVE_PWM) * (clamped / 100.0f));
    return static_cast<uint8_t>(clampFloat(scaled, 0.0f, 255.0f));
}

void MotorController::applyMotorHardware(uint8_t in1, uint8_t in2, uint8_t pwmPin,
                                         uint8_t pwmChannel, float percent,
                                         bool invert, float trim) {
    float effective = percent * trim;
    if (invert) {
        effective = -effective;
    }

    if (fabsf(effective) < 1.0f) {
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);
        writePwm(pwmPin, pwmChannel, 0);
        return;
    }

    if (effective > 0.0f) {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
    } else {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
    }

    writePwm(pwmPin, pwmChannel, percentToPwm(fabsf(effective)));
}

void MotorController::writePwm(uint8_t pin, uint8_t channel, uint8_t duty) {
#if defined(ESP32)
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    (void)channel;
    ledcWrite(pin, duty);
  #else
    (void)pin;
    ledcWrite(channel, duty);
  #endif
#else
    (void)channel;
    analogWrite(pin, duty);
#endif
}
