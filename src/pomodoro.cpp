#include "pomodoro.h"

void Pomodoro::increaseWorkTime() noexcept {
    if (_workMinutes < 120) {
        _workMinutes+=5;
    }
}

void Pomodoro::decreaseWorkTime() noexcept {
    if (_workMinutes > 5) {
        _workMinutes-=5;
    }
}

void Pomodoro::increaseBreakTime() noexcept {
    if (_breakMinutes < 60) {
        _breakMinutes++;
    }
}

void Pomodoro::decreaseBreakTime() noexcept {
    if (_breakMinutes > 1) {
        _breakMinutes--;
    }
}

void Pomodoro::increaseSessions() noexcept {
    if (_howManySessions < 10) {
        _howManySessions++;
    }
}

void Pomodoro::decreaseSessions() noexcept {
    if (_howManySessions > 1) {
        _howManySessions--;
    }
}


void Pomodoro::start() noexcept {
    if (_state == PomodoroState::READY) {
        _state = PomodoroState::WORK;
        _remainingSeconds = _workMinutes * 60;
    }
    else if (_state == PomodoroState::PAUSED) {
        _state = _previousState;
    }
    else {
        return;
    }

    _lastUpdateTime = millis();
}

void Pomodoro::pause() noexcept {
    if (_state == PomodoroState::WORK ||
        _state == PomodoroState::BREAK) {
        _previousState = _state;
        _state = PomodoroState::PAUSED;
    }
}

void Pomodoro::reset() noexcept {
    _state = PomodoroState::READY;
    _previousState = PomodoroState::WORK;
    _remainingSeconds = 0;
    _currentSession = 1;
    _lastUpdateTime = 0;
}

void Pomodoro::update() noexcept {
    if (_state != PomodoroState::WORK &&
        _state != PomodoroState::BREAK) {
        return;
    }

    unsigned long now = millis();

    if (now - _lastUpdateTime < 1000) {
        return;
    }

    _lastUpdateTime += 1000;

    if (_remainingSeconds > 0) {
        _remainingSeconds--;
    }

    if (_remainingSeconds > 0) {
        return;
    }

    if (_state == PomodoroState::WORK) {
        if (_currentSession < _howManySessions) {
            _state = PomodoroState::BREAK;
            _remainingSeconds = _breakMinutes * 60;
        } else {
            _state = PomodoroState::FINISHED;
        }
    } else {
        _currentSession++;
        _state = PomodoroState::WORK;
        _remainingSeconds = _workMinutes * 60;
    }
}

