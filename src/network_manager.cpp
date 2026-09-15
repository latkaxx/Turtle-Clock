#include "network_manager.h"

Network::Network(const char* wifiSSID, const char* wifiPass, const char* hotspotSSID, const char* hotspotPass) noexcept
        : _wifiSSID(wifiSSID), _wifiPass(wifiPass), _hotspotSSID(hotspotSSID), _hotspotPass(hotspotPass) {}

void Network::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(_wifiSSID, _wifiPass);
    if (WiFi.waitForConnectResult() != WL_CONNECTED) {
        Serial.println("WiFi connection failed. Testing hotspot...");
        _state = State::CONNECTING_HOTSPOT;
        WiFi.begin(_hotspotSSID, _hotspotPass);
        if (WiFi.waitForConnectResult() != WL_CONNECTED) {
            Serial.println("Hotspot connection failed.");
            _state = State::OFFLINE;
        } else {
            Serial.println("Hotspot connected successfully.");
            _state = State::CONNECTED;
            configTzTime(NTP_TIMEZONE, NTP_SERVER);
        }
    } else {
        Serial.println("WiFi connected successfully.");
        _state = State::CONNECTED;
        configTzTime(NTP_TIMEZONE, NTP_SERVER);
    }
}