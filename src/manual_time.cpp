#include "manual_time.h"

void ManualTime::increaseHour() {
    if (_hours >= 23) {
        _hours = 0;
    }
    else {_hours += 1;}
}

void ManualTime::decreaseHour() {
    if (_hours == 0) {
        _hours = 23;
    }
    else {_hours -= 1;}
}

void ManualTime::increaseMinutes() {
    if (_minutes >= 59) {
        _minutes = 0;
    }
    else {_minutes +=1; }
}

void ManualTime::decreaseMinutes() {
    if (_minutes == 0) {
        _minutes = 59;
    }
    else {_minutes -=1; }
}

ManualTime::Time ManualTime::getTime() const {
    return Time{_hours, _minutes};
}