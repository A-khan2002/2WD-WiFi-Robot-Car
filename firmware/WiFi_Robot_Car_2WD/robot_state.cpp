#include "robot_state.h"
#include "logger.h"
#include "config.h"

RobotStateManager::RobotStateManager(MotorController& motors, SafetyManager& safety)
    : _motors(motors),
      _safety(safety),
      _motionState(RobotMotionState::STOPPED),
      _speedPercent(DEFAULT_SPEED_PERCENT) {}

void RobotStateManager::begin() {
    _motionState = RobotMotionState::STOPPED;
    _speedPercent = (DEFAULT_SPEED_PERCENT <= MAX_SPEED_PERCENT)
                        ? DEFAULT_SPEED_PERCENT
                        : MAX_SPEED_PERCENT;
    _motors.emergencyStopImmediate();
    Logger::info("STATE", "Ready — awaiting valid operator command");
}

const char* RobotStateManager::getMotionStateName() const {
    switch (_motionState) {
        case RobotMotionState::STOPPED:   return "STOPPED";
        case RobotMotionState::FORWARD:   return "FORWARD";
        case RobotMotionState::REVERSE:   return "REVERSE";
        case RobotMotionState::LEFT:      return "LEFT";
        case RobotMotionState::RIGHT:     return "RIGHT";
        case RobotMotionState::CUSTOM_LR: return "CUSTOM_LR";
        case RobotMotionState::ESTOP:     return "ESTOP";
        case RobotMotionState::COMM_LOST: return "COMM_LOST";
        default:                          return "UNKNOWN";
    }
}

void RobotStateManager::handleTextCommand(const String& rawCmd) {
    String cmd = rawCmd;
    cmd.trim();
    cmd.toUpperCase();

    if (cmd.length() == 0) {
        return;
    }

    // Always allow E-STOP and RESET regardless of watchdog state.
    if (cmd == "ESTOP") {
        _safety.triggerEmergencyStop("OPERATOR_ESTOP");
        _motors.emergencyStopImmediate();
        _motionState = RobotMotionState::ESTOP;
        return;
    }

    if (cmd == "RESET") {
        _safety.clearEmergencyStop();
        _motors.emergencyStopImmediate();
        _motionState = RobotMotionState::STOPPED;
        return;
    }

    // Valid packet received: refresh watchdog timer.
    _safety.notifyCommandReceived();

    if (cmd == "PING") {
        return;
    }

    if (cmd.startsWith("SPEED:")) {
        int val = cmd.substring(6).toInt();
        if (val < 0) val = 0;
        if (val > MAX_SPEED_PERCENT) val = MAX_SPEED_PERCENT;
        _speedPercent = static_cast<uint8_t>(val);
        // Re-apply active directional motion at the new speed.
        if (!_safety.isEmergencyStopped()) {
            if (_motionState == RobotMotionState::FORWARD ||
                _motionState == RobotMotionState::REVERSE ||
                _motionState == RobotMotionState::LEFT ||
                _motionState == RobotMotionState::RIGHT) {
                applyDirectionalCommand(_motionState);
            }
        }
        return;
    }

    if (cmd.startsWith("CAL:")) {
        handleCalibrationCommand(cmd.substring(4));
        return;
    }

    if (_safety.isEmergencyStopped()) {
        _motors.emergencyStopImmediate();
        _motionState = RobotMotionState::ESTOP;
        return;
    }

    if (cmd == "STOP") {
        _motors.stopSmooth();
        _motionState = RobotMotionState::STOPPED;
    } else if (cmd == "FWD") {
        applyDirectionalCommand(RobotMotionState::FORWARD);
    } else if (cmd == "REV") {
        applyDirectionalCommand(RobotMotionState::REVERSE);
    } else if (cmd == "LEFT") {
        applyDirectionalCommand(RobotMotionState::LEFT);
    } else if (cmd == "RIGHT") {
        applyDirectionalCommand(RobotMotionState::RIGHT);
    } else if (cmd.startsWith("LR:")) {
        handleDifferentialCommand(cmd.substring(3));
    } else {
        Logger::warn("CMD", String("Ignored unknown command: ") + cmd);
    }
}

void RobotStateManager::applyDirectionalCommand(RobotMotionState dir) {
    const float spd = static_cast<float>(_speedPercent);
    _motionState = dir;

    switch (dir) {
        case RobotMotionState::FORWARD:
            _motors.setTarget(spd, spd);
            break;
        case RobotMotionState::REVERSE:
            _motors.setTarget(-spd, -spd);
            break;
        case RobotMotionState::LEFT:
            _motors.setTarget(-spd * 0.85f, spd * 0.85f);
            break;
        case RobotMotionState::RIGHT:
            _motors.setTarget(spd * 0.85f, -spd * 0.85f);
            break;
        default:
            _motors.stopSmooth();
            _motionState = RobotMotionState::STOPPED;
            break;
    }
}

// Format: "LR:<leftPct>,<rightPct>" where values are -100..100.
void RobotStateManager::handleDifferentialCommand(const String& payload) {
    const int comma = payload.indexOf(',');
    if (comma < 0) {
        return;
    }
    const float left  = payload.substring(0, comma).toFloat();
    const float right = payload.substring(comma + 1).toFloat();
    _motors.setTarget(left, right);
    _motionState = (left == 0.0f && right == 0.0f)
                       ? RobotMotionState::STOPPED
                       : RobotMotionState::CUSTOM_LR;
}

// Format: "CAL:<invL>,<invR>,<trimL>,<trimR>" (inv: 0|1, trim: 0.5..1.0).
void RobotStateManager::handleCalibrationCommand(const String& payload) {
    int c1 = payload.indexOf(',');
    int c2 = (c1 >= 0) ? payload.indexOf(',', c1 + 1) : -1;
    int c3 = (c2 >= 0) ? payload.indexOf(',', c2 + 1) : -1;
    if (c1 < 0 || c2 < 0 || c3 < 0) {
        Logger::warn("CAL", "Invalid CAL payload");
        return;
    }
    const bool invL = payload.substring(0, c1).toInt() != 0;
    const bool invR = payload.substring(c1 + 1, c2).toInt() != 0;
    const float trimL = payload.substring(c2 + 1, c3).toFloat();
    const float trimR = payload.substring(c3 + 1).toFloat();
    _motors.setInvert(invL, invR);
    _motors.setTrim(trimL, trimR);
    Logger::info("CAL", "Updated motor calibration parameters");
}

void RobotStateManager::handleDisconnect() {
    _safety.notifyClientDisconnected();
    _motors.emergencyStopImmediate();
    _motionState = _safety.isEmergencyStopped()
                       ? RobotMotionState::ESTOP
                       : RobotMotionState::COMM_LOST;
}

void RobotStateManager::update() {
    _safety.update();

    if (_safety.isEmergencyStopped()) {
        _motors.emergencyStopImmediate();
        _motionState = RobotMotionState::ESTOP;
        return;
    }

    if (_safety.isWatchdogTimedOut()) {
        _motors.emergencyStopImmediate();
        _motionState = RobotMotionState::COMM_LOST;
        return;
    }

    _motors.update();
}

String RobotStateManager::buildTelemetryJson(bool staConnected, const String& ipAddress) const {
    String json;
    json.reserve(192);
    json += "{\"state\":\"";
    json += getMotionStateName();
    json += "\",\"speed\":";
    json += String(_speedPercent);
    json += ",\"maxSpeed\":";
    json += String(_motors.getMaxSpeedPercent());
    json += ",\"left\":";
    json += String(static_cast<int>(_motors.getCurrentLeft()));
    json += ",\"right\":";
    json += String(static_cast<int>(_motors.getCurrentRight()));
    json += ",\"estop\":";
    json += (_safety.isEmergencyStopped() ? "true" : "false");
    json += ",\"fault\":\"";
    json += _safety.getFaultReason();
    json += "\",\"wifiMode\":\"";
    json += (staConnected ? "STA" : "AP");
    json += "\",\"ip\":\"";
    json += ipAddress;
    json += "\"}";
    return json;
}
