#pragma once
#include <WiFi.h>
#include "wifi_pass.h"

class Network {
public:
    enum class State {
        CONNECTING_WIFI,
        CONNECTING_HOTSPOT,
        CONNECTED,
        OFFLINE
    };
    
    Network();

    void begin();

    [[nodiscard]] State getState() const noexcept {return _state; }
private:
    State _state{State::CONNECTING_WIFI};
};