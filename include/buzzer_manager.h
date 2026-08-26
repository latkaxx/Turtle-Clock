#pragma once

#include <Arduino.h>

class Buzzer {
public:
    enum class Sound : uint8_t {
        CLICK,
        POMODORO_WORK_END,
        POMODORO_BREAK_END,
        STARTUP
    };

    explicit Buzzer(uint8_t pin) noexcept;

    void begin() const;
    void play(Sound sound);
    void stop();
    
    void setMuted(bool state) noexcept { _isMuted = state; }
    void toggleMute() noexcept { _isMuted = !_isMuted; }
    [[nodiscard]] bool isMuted() const noexcept { return _isMuted; }
    [[nodiscard]] bool isPlaying() const noexcept { return _isPlaying; }
    void update();

private:
    uint8_t _pin{255}; //invalid pin by default
    bool _isMuted{false};
    bool _isPlaying{false};

    Sound _currentSound{Sound::CLICK};
    uint32_t _patternStartTime{0};
    uint8_t _step{0};

    void playTone(uint16_t frequency, uint16_t duration);
};