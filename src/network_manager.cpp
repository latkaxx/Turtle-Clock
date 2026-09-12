#include "network_manager.h"

Network::Network() {}

void Network::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    if (WiFi.waitForConnectResult() != WL_CONNECTED) {
        Serial.println("WiFi connection failed. Testing hotspot...");
        _state = State::CONNECTING_HOTSPOT;
        WiFi.begin(HOTSPOT_SSID, HOTSPOT_PASS);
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