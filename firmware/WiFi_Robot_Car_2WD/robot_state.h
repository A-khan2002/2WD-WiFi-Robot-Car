#ifndef ROBOT_STATE_H
#define ROBOT_STATE_H

#include <Arduino.h>
#include "motor_controller.h"
#include "safety_manager.h"

enum class RobotMotionState : uint8_t {
    STOPPED = 0,
    FORWARD,
    REVERSE,
    LEFT,
    RIGHT,
    CUSTOM_LR,
    ESTOP,
    COMM_LOST
};

// Coordinates high-level commands, calibration, speed limits, and safety state.
class RobotStateManager {
public:
    RobotStateManager(MotorController& motors, SafetyManager& safety);

    void begin();
    void handleTextCommand(const String& rawCmd);
    void handleDisconnect();
    void update();

    RobotMotionState getMotionState() const { return _motionState; }
    const char* getMotionStateName() const;
    uint8_t getSpeedPercent() const { return _speedPercent; }
    String buildTelemetryJson(bool staConnected, const String& ipAddress) const;

private:
    void applyDirectionalCommand(RobotMotionState dir);
    void handleDifferentialCommand(const String& payload);
    void handleCalibrationCommand(const String& payload);

    MotorController& _motors;
    SafetyManager& _safety;
    RobotMotionState _motionState;
    uint8_t _speedPercent;
};

#endif // ROBOT_STATE_H
