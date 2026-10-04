#pragma once

#include <Arduino.h>

enum class Field {
    HOURS,
    MINUTES
};

class ManualTime {
public:
    struct Time {
        uint8_t hours;
        uint8_t minutes;
    };
    void increaseHour();
    void decreaseHour();
    void increaseMinutes();
    void decreaseMinutes();

    Time getTime() const;
private:
    uint8_t _hours{0};
    uint8_t _minutes{0};
};