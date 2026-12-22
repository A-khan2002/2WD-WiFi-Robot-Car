#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>
#include "config.h"

// Hardware-abstracted dual DC motor controller with:
//   - TB6612FNG and L298N / L293D driver support
//   - Direction inversion and trim calibration
//   - Maximum speed cap and minimum stiction compensation
//   - Non-blocking smooth acceleration and deceleration ramping
//   - Guaranteed stopped state at initialization
class MotorController {
public:
    MotorController();

    void begin();
    void setTarget(float leftPercent, float rightPercent);
    void setTargetImmediate(float leftPercent, float rightPercent);
    void stopSmooth();
    void emergencyStopImmediate();
    void update();

    void setMaxSpeedPercent(uint8_t maxPercent);
    uint8_t getMaxSpeedPercent() const { return _maxSpeedPercent; }

    void setInvert(bool invertLeft, bool invertRight);
    void setTrim(float leftTrim, float rightTrim);

    float getCurrentLeft() const  { return _currentLeft; }
    float getCurrentRight() const { return _currentRight; }
    float getTargetLeft() const   { return _targetLeft; }
    float getTargetRight() const  { return _targetRight; }

private:
    void applyMotorHardware(uint8_t in1, uint8_t in2, uint8_t pwmPin,
                            uint8_t pwmChannel, float percent,
                            bool invert, float trim);
    void writePwm(uint8_t pin, uint8_t channel, uint8_t duty);
    float stepToward(float current, float target, float dtSec) const;
    uint8_t percentToPwm(float absPercent) const;

    float _currentLeft;
    float _currentRight;
    float _targetLeft;
    float _targetRight;

    uint8_t _maxSpeedPercent;
    bool _invertLeft;
    bool _invertRight;
    float _trimLeft;
    float _trimRight;

    uint32_t _lastRampMs;
};

#endif // MOTOR_CONTROLLER_H
