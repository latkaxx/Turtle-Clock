#include "network_manager.h"

Network::Network(const char* wifiSSID, const char* wifiPass, const char* hotspotSSID, const char* hotspotPass) noexcept
        : _wifiSSID(wifiSSID), _wifiPass(wifiPass), _hotspotSSID(hotspotSSID), _hotspotPass(hotspotPass) {}

void Network::begin() {
    _state = State::CONNECTING_WIFI;
    WiFi.mode(WIFI_STA);
    WiFi.begin(_wifiSSID, _wifiPass);
    _connectionTimer = millis();
}

void Network::update() {
    if (WiFi.status() == WL_CONNECTED) {
        if (_state != State::CONNECTED) {
            Serial.println("Network connected.");
            _state = State::CONNECTED;
            configTzTime(NTP_TIMEZONE, NTP_SERVER);
        }
    } else if (_state == State::CONNECTING_WIFI && millis() - _connectionTimer >= 10000) {
        Serial.println("Switching to hotspot mode.");
        WiFi.mode(WIFI_STA);
        WiFi.begin(_hotspotSSID, _hotspotPass);
        _state = State::CONNECTING_HOTSPOT;
        _connectionTimer = millis();

    } else if (_state == State::CONNECTING_HOTSPOT && millis() - _connectionTimer >= 10000) {
        _state = State::OFFLINE;
    }
}