#include "buttons_manager.h"

ButtonManager::ButtonManager(uint8_t pinSW1, uint8_t pinSW2, uint8_t pinSW3, uint8_t pinSW4) noexcept {
    _pins[0] = pinSW1;
    _pins[1] = pinSW2;
    _pins[2] = pinSW3;
    _pins[3] = pinSW4;
}

void ButtonManager::begin() {
    for (uint8_t i = 0; i < NUM_BUTTONS; ++i) {
        if (_pins[i] != 255) {
            pinMode(_pins[i], INPUT_PULLUP);
        }
    }
}

ButtonManager::ButtonEvent ButtonManager::update() {
    ButtonEvent result{};
    const uint32_t now = millis();

    for (uint8_t i = 0; i < NUM_BUTTONS; ++i) {
        if (_pins[i] == 255) continue;
        const bool reading = digitalRead(_pins[i]);

        if (reading != _lastState[i]) {
            _pressStartTime[i] = now;
            _lastState[i] = reading;
        }

        if ((now - _pressStartTime[i]) > DEBOUNCE_MS) {
            if (reading != _currentState[i]) {
                _currentState[i] = reading;

                if (_currentState[i] == LOW) {
                    _longPressHandled[i] = false;
                } 
                else {
                    if (!_longPressHandled[i]) {
                        result.button = static_cast<ButtonId>(i);
                        result.event = Event::Click;
                    }
                }
            }
        }
        if (_currentState[i] == LOW && !_longPressHandled[i]) {
            if ((now - _pressStartTime[i]) >= LONG_PRESS_MS) {
                _longPressHandled[i] = true;
                result.button = static_cast<ButtonId>(i);
                result.event = Event::LongPress;
            }
        }
    }

    return result;
}