#include <Arduino.h>
#include "buzzer_manager.h"
#include "config.h"

Buzzer::Buzzer(uint8_t pin) noexcept : _pin(pin) {}

void Buzzer::begin() const {
    if (_pin != 255) {
        pinMode(_pin, OUTPUT);
    }
}

void Buzzer::play(Sound sound) {
    if (_isMuted || _pin == 255) {
        return;
    }

    _currentSound = sound;
    _patternStartTime = millis();
    _step = 0;
    _isPlaying = true;
}

void Buzzer::stop() {
    if (_pin != 255) {
        noTone(_pin);
    }
    _isPlaying = false;
    _step = 0;
}

void Buzzer::playTone(uint16_t frequency, uint16_t duration) {
    if (_isMuted || _pin == 255) {
        return;
    }
    if (_pin != 255) {
        tone(_pin, frequency, duration);
    }
}

void Buzzer::update() {
    if (!_isPlaying) return;

    const uint32_t elapsed = millis() - _patternStartTime;

    switch (_currentSound) {
        case Sound::CLICK:
            if (_step == 0) {
                playTone(1000, 30);
                _step = 1;
            } else if (elapsed >= 30) {
                stop();
            }
            break;

        case Sound::POMODORO_WORK_END:
            if (_step == 0) {
                playTone(2000, 200);
                _step = 1;
            } else if (_step == 1 && elapsed >= 300) {
                playTone(2500, 200);
                _step = 2;
            } else if (_step == 2 && elapsed >= 500) {
                stop();
            }
            break;

        case Sound::POMODORO_BREAK_END:
            if (_step == 0) {
                playTone(1500, 150);
                _step = 1;
            } else if (_step == 1 && elapsed >= 200) {
                playTone(1000, 300);
                _step = 2;
            } else if (_step == 2 && elapsed >= 500) {
                stop();
            }
            break;

        case Sound::STARTUP:
            if (_step == 0) {
                playTone(800, 100);
                _step = 1;
            } else if (_step == 1 && elapsed >= 120) {
                playTone(1200, 150);
                _step = 2;
            } else if (_step == 2 && elapsed >= 300) {
                stop();
            }
            break;
    }
}