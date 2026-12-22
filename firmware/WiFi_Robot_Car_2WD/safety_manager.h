#ifndef SAFETY_MANAGER_H
#define SAFETY_MANAGER_H

#include <Arduino.h>
#include "config.h"

// Handles latched emergency stop and communication loss watchdog.
class SafetyManager {
public:
    SafetyManager();

    void begin();
    void notifyCommandReceived();
    void triggerEmergencyStop(const char* reason);
    void clearEmergencyStop();
    void notifyClientDisconnected();

    // Returns true if motors must remain halted right now.
    bool isMotionBlocked() const;
    bool isEmergencyStopped() const { return _estopLatched; }
    bool isWatchdogTimedOut() const { return _watchdogTimedOut; }
    const char* getFaultReason() const { return _faultReason; }

    void update();

private:
    bool _estopLatched;
    bool _watchdogTimedOut;
    bool _hasReceivedCommand;
    uint32_t _lastCommandMs;
    const char* _faultReason;
};

#endif // SAFETY_MANAGER_H
