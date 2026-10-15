#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include "sensor_manager.h"
#include "network_manager.h"
#include "manual_time.h"

enum class PomodoroActivity : uint8_t {
    STUDY,
    READING,
    EXERCISE,
    WORK,
    OTHER,
    COUNT
};

class DisplayManager {
public:
    enum class Language : uint8_t {
        ENGLISH,
        POLISH,
        GERMAN,
        COUNT
    };

    enum class Screen : uint8_t {
        LANGUAGE_SELECTION,
        WELCOME,
        CONNECTION,
        MANUAL_TIME,
        MAIN_CLOCK,
        TEMPERATURE_HUMIDITY,
        /*POMODORO_CONFIG,
        POMODORO_RUN,
        SPOTIFY*/
    };

    DisplayManager() noexcept;

    void begin();
    void update(
        /*SensorManager::ComfortStatus comfort,
        float temperature,
        float humidity,
        bool isMuted,
        uint8_t workMinutes,
        uint8_t breakMinutes,
        PomodoroActivity activity,
        uint16_t currentTimerSeconds,
        bool isBreakActive,*/
        bool isMuted,
        const tm& timeinfo,
        Network::State networkState,
        ManualTime::Time manualTime,
        float temperature,
        float humidity,
        SensorManager::ComfortStatus comfort
    );

    void setScreen(Screen newScreen) noexcept { 
        _currentScreen = newScreen; 
        _needsRedraw = true; 
    }
    [[nodiscard]] Screen getCurrentScreen() const noexcept {return _currentScreen; }

    void nextLanguage() noexcept;
    void previousLanguage() noexcept;
    void setLanguage(Language lang) noexcept {_currentLanguage = lang; _needsRedraw = true; }
    [[nodiscard]] Language getLanguage() const noexcept {return _currentLanguage; }

    void requestRedraw() noexcept { _needsRedraw = true; }

private:
    U8G2_SH1106_128X64_NONAME_F_HW_I2C _u8g2;

    Screen _currentScreen{Screen::LANGUAGE_SELECTION};
    Language _currentLanguage{Language::POLISH};

    bool _needsRedraw{true};
    uint32_t _lastFrameTime{0};
    
    void drawCenteredText(const char* text, uint8_t y);

    void drawWaterBar(uint8_t count);
    void drawLanguageSelectScreen();
    void drawWelcomeScreen();
    void drawConnectionScreen(Network::State networkState);
    void drawManualTimeSettingScreen(ManualTime::Time manualTime);
    void drawMainClockScreen(bool isMuted, const tm& timeinfo);
    void drawTempHumScreen(SensorManager::ComfortStatus comfort, float temp, float hum);
    void drawPomodoroConfigScreen(uint8_t workMin, uint8_t breakMin, PomodoroActivity activity, uint8_t selectedField);
    void drawPomodoroTimerScreen(uint16_t remainingSeconds, PomodoroActivity activity, bool isBreak);

    [[nodiscard]] const char* getActivityText(PomodoroActivity act) const;
};

