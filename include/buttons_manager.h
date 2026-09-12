#pragma once

#include <Arduino.h>
#include "config.h"

class ButtonManager {
public:
    enum class ButtonId : uint8_t {
        SW1,
        SW2,
        SW3,
        SW4,
        Count
    };

    enum class Event : uint8_t {
        None,
        Click,
        LongPress
    };

    struct ButtonEvent {
        ButtonId button{ButtonId::SW1};
        Event event{Event::None};
        ButtonEvent(ButtonId b = ButtonId::SW1, Event e = Event::None) : button(b), event(e) {}
    };

    explicit ButtonManager(
        uint8_t pinSW1 = Config::Pins::SW1,
        uint8_t pinSW2 = Config::Pins::SW2,
        uint8_t pinSW3 = Config::Pins::SW3,
        uint8_t pinSW4 = Config::Pins::SW4
    ) noexcept;

    void begin();
    [[nodiscard]] ButtonEvent update();

private:
    static constexpr uint8_t NUM_BUTTONS = 4;
    static constexpr uint32_t DEBOUNCE_MS = 50;
    static constexpr uint32_t LONG_PRESS_MS = 1000;

    uint8_t _pins[NUM_BUTTONS]{255, 255, 255, 255};
    
    bool _lastState[NUM_BUTTONS]{HIGH, HIGH, HIGH, HIGH};
    bool _currentState[NUM_BUTTONS]{HIGH, HIGH, HIGH, HIGH};
    uint32_t _pressStartTime[NUM_BUTTONS]{0, 0, 0, 0};
    bool _longPressHandled[NUM_BUTTONS]{false, false, false, false};
};