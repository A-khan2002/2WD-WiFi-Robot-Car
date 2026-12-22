#include "wifi_comms.h"
#include "config.h"
#include "logger.h"
#include "web_ui.h"
#include <WiFi.h>

WiFiComms::WiFiComms(RobotStateManager& stateManager)
    : _state(stateManager),
      _httpServer(HTTP_SERVER_PORT),
      _wsServer(WS_SERVER_PORT),
      _staConnected(false),
      _lastTelemetryMs(0) {}

void WiFiComms::begin() {
    _staConnected = false;

    if (WIFI_ENABLE_STA) {
        _staConnected = tryConnectStation();
    }

    if (!_staConnected) {
        startAccessPoint();
    }

    _httpServer.on("/", HTTP_GET, [this]() {
        _httpServer.send_P(200, "text/html", WEB_UI_HTML);
    });

    _httpServer.on("/status", HTTP_GET, [this]() {
        _httpServer.send(200, "application/json",
                         _state.buildTelemetryJson(_staConnected, getActiveIp()));
    });

    _httpServer.begin();
    Logger::info("HTTP", String("Server ready at http://") + getActiveIp());

    _wsServer.begin();
    _wsServer.onEvent([this](uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
        this->handleWebSocketEvent(num, type, payload, length);
    });
    Logger::info("WS", String("WebSocket server listening on port ") + String(WS_SERVER_PORT));
}

bool WiFiComms::tryConnectStation() {
    Logger::info("WIFI", String("Connecting STA to: ") + WIFI_STA_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASSWORD);

    const uint32_t startMs = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < WIFI_STA_TIMEOUT_MS) {
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) {
        Logger::info("WIFI", String("STA connected, IP: ") + WiFi.localIP().toString());
        return true;
    }

    Logger::warn("WIFI", "STA connection timed out — falling back to AP mode");
    WiFi.disconnect(true);
    return false;
}

void WiFiComms::startAccessPoint() {
    WiFi.mode(WIFI_AP);
    const bool hasPassword = (WIFI_AP_PASSWORD != nullptr) && (strlen(WIFI_AP_PASSWORD) >= 8);
    if (hasPassword) {
        WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD, WIFI_AP_CHANNEL, 0, WIFI_AP_MAX_CONN);
    } else {
        WiFi.softAP(WIFI_AP_SSID, nullptr, WIFI_AP_CHANNEL, 0, WIFI_AP_MAX_CONN);
    }
    Logger::info("WIFI", String("AP started — SSID: ") + WIFI_AP_SSID +
                         " | IP: " + WiFi.softAPIP().toString());
}

String WiFiComms::getActiveIp() const {
    return _staConnected ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
}

void WiFiComms::handleWebSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
    switch (type) {
        case WStype_CONNECTED: {
            Logger::info("WS", String("Client #") + String(num) + " connected");
            String tele = _state.buildTelemetryJson(_staConnected, getActiveIp());
            _wsServer.sendTXT(num, tele);
            break;
        }
        case WStype_DISCONNECTED: {
            Logger::warn("WS", String("Client #") + String(num) + " disconnected");
            _state.handleDisconnect();
            break;
        }
        case WStype_TEXT: {
            if (payload != nullptr && length > 0 && length < 96) {
                char buf[96];
                memcpy(buf, payload, length);
                buf[length] = '\0';
                _state.handleTextCommand(String(buf));
            }
            break;
        }
        default:
            break;
    }
}

void WiFiComms::update() {
    _httpServer.handleClient();
    _wsServer.loop();

    const uint32_t now = millis();
    if ((now - _lastTelemetryMs) >= TELEMETRY_INTERVAL_MS) {
        _lastTelemetryMs = now;
        if (_wsServer.connectedClients() > 0) {
            String tele = _state.buildTelemetryJson(_staConnected, getActiveIp());
            _wsServer.broadcastTXT(tele);
        }
    }
}
