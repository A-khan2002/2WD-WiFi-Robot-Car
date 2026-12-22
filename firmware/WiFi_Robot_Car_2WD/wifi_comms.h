#ifndef WIFI_COMMS_H
#define WIFI_COMMS_H

#include <Arduino.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include "robot_state.h"

// Manages AP + optional STA Wi-Fi, HTTP page serving, and WebSocket command link.
class WiFiComms {
public:
    explicit WiFiComms(RobotStateManager& stateManager);

    void begin();
    void update();

    bool isStaConnected() const { return _staConnected; }
    String getActiveIp() const;

private:
    bool tryConnectStation();
    void startAccessPoint();
    void handleWebSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length);

    RobotStateManager& _state;
    WebServer _httpServer;
    WebSocketsServer _wsServer;
    bool _staConnected;
    uint32_t _lastTelemetryMs;
};

#endif // WIFI_COMMS_H
