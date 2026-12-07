#pragma once
#include <cstdint>

enum class PomodoroConfig {
    WORK_MIN,
    BREAK_MIN,
    HOW_MANY_SESSIONS,
    COUNT
};

enum class PomodoroActivity : uint8_t {
    STUDY,
    READING,
    EXERCISE,
    WORK,
    OTHER,
    COUNT
};

class Pomodoro {
public:
    Pomodoro() noexcept = default;

    void setWorkMinutes(uint8_t minutes) noexcept { _workMinutes = minutes; }
    void setBreakMinutes(uint8_t minutes) noexcept { _breakMinutes = minutes; }
    void setHowManySessions(uint8_t sessions) noexcept { _howManySessions = sessions; }
    void setCurrentSession(uint8_t session) noexcept { _currentSession = session; }
    void setActivity(PomodoroActivity activity) noexcept { _activity = activity; }

    [[nodiscard]] uint8_t getWorkMinutes() const noexcept { return _workMinutes; }
    [[nodiscard]] uint8_t getBreakMinutes() const noexcept { return _breakMinutes; }
    [[nodiscard]] uint8_t getHowManySessions() const noexcept { return _howManySessions; }
    [[nodiscard]] uint8_t getCurrentSession() const noexcept { return _currentSession; }
    [[nodiscard]] PomodoroActivity getActivity() const noexcept { return _activity; }

    void increaseWorkTime() noexcept;
    void decreaseWorkTime() noexcept;

    void increaseBreakTime() noexcept;
    void decreaseBreakTime() noexcept;

    void increaseSessions() noexcept;
    void decreaseSessions() noexcept;    

    void start() noexcept;
    void pause() noexcept;    
    void reset() noexcept;
    void update() noexcept;

    [[nodiscard]] bool isRunning() const noexcept { return _isRunning; }
    [[nodiscard]] bool isBreakActive() const noexcept { return _isBreakActive; }
    [[nodiscard]] uint16_t getRemainingSeconds() const noexcept { return _remainingSeconds; }
private:
    uint8_t _workMinutes{25};
    uint8_t _breakMinutes{5};
    uint8_t _howManySessions{4};
    uint8_t _currentSession{0};
    uint16_t _remainingSeconds{0};
    bool _isBreakActive{false};
    bool _isRunning{false};
    PomodoroActivity _activity{PomodoroActivity::STUDY};
};