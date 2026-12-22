#include "safety_manager.h"
#include "logger.h"

SafetyManager::SafetyManager()
    : _estopLatched(false),
      _watchdogTimedOut(false),
      _hasReceivedCommand(false),
      _lastCommandMs(0),
      _faultReason("NONE") {}

void SafetyManager::begin() {
    _estopLatched = false;
    _watchdogTimedOut = false;
    _hasReceivedCommand = false;
    _lastCommandMs = millis();
    _faultReason = "NONE";
    Logger::info("SAFE", "Safety watchdog armed (awaiting valid command)");
}

void SafetyManager::notifyCommandReceived() {
    _lastCommandMs = millis();
    _hasReceivedCommand = true;
    if (_watchdogTimedOut && !_estopLatched) {
        _watchdogTimedOut = false;
        _faultReason = "NONE";
        Logger::info("SAFE", "Communication restored");
    }
}

void SafetyManager::triggerEmergencyStop(const char* reason) {
    if (!_estopLatched) {
        _estopLatched = true;
        _faultReason = reason;
        Logger::warn("SAFE", String("E-STOP latched: ") + reason);
    }
}

void SafetyManager::clearEmergencyStop() {
    _estopLatched = false;
    _watchdogTimedOut = false;
    _faultReason = "NONE";
    _lastCommandMs = millis();
    Logger::info("SAFE", "E-STOP cleared by operator");
}

void SafetyManager::notifyClientDisconnected() {
    _watchdogTimedOut = true;
    _faultReason = "CLIENT_DISCONNECTED";
    Logger::warn("SAFE", "Client disconnected — motors stopped");
}

bool SafetyManager::isMotionBlocked() const {
    return _estopLatched || _watchdogTimedOut || !_hasReceivedCommand;
}

void SafetyManager::update() {
    if (!_hasReceivedCommand || _estopLatched) {
        return;
    }

    const uint32_t elapsed = millis() - _lastCommandMs;
    if (elapsed > CMD_WATCHDOG_TIMEOUT_MS) {
        if (!_watchdogTimedOut) {
            _watchdogTimedOut = true;
            _faultReason = "CMD_TIMEOUT";
            Logger::warn("SAFE", "Command watchdog timeout — motors stopped");
        }
    }
}
