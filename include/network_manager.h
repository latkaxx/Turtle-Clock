#pragma once
#include <WiFi.h>

class Network {
public:
    enum class State {
        CONNECTING_WIFI,
        CONNECTING_HOTSPOT,
        CONNECTED,
        OFFLINE
    };
    
    Network(const char* wifiSSID, const char* wifiPass, const char* hotspotSSID, const char* hotspotPass) noexcept;

    void begin();
    void update();

    [[nodiscard]] State getState() const noexcept {return _state; }
private:
    uint32_t _connectionTimer{0};

    State _state{State::CONNECTING_WIFI};
    const char* _wifiSSID;
    const char* _wifiPass;
    const char* _hotspotSSID;
    const char* _hotspotPass;

    static constexpr const char* NTP_SERVER = "pool.ntp.org";
    static constexpr const char* NTP_TIMEZONE = "CET-1CEST,M3.5.0,M10.5.0/3";
};