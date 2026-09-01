#include "display_manager.h"
#include <Wire.h>
#include "config.h"

struct Translations {
    const char* langName;
    const char* titleLang;
    const char* titlePomodoro;
    const char* workTime;
    const char* breakTime;
    const char* activity;
    const char* statusBreak;
    const char* statusFocus;
    const char* activities[4]; // Study, Reading, Exercise, other <- to change
};

static const Translations LOCALES[3] = {
    //Polski
    {
        "Polski",
        "WYBIERZ JEZYK",
        "POMODORO SETUP",
        "Praca:",
        "Przerwa:",
        "Tryb:",
        "PRZERWA",
        "SKUPIENIE",
        {"Nauka", "Czytanie", "Cwiczenia", "Praca"}
    },
    //English
    {
        "English",
        "SELECT LANGUAGE",
        "POMODORO SETUP",
        "Work:",
        "Break:",
        "Mode:",
        "BREAK",
        "FOCUS",
        {"Study", "Reading", "Exercise", "Work"}
    },
    //Deutsch
    {
        "Deutsch",
        "SPRACHE WAHLEN",
        "POMODORO SETUP",
        "Arbeit:",
        "Pause:",
        "Modus:",
        "PAUSE",
        "FOKUS",
        {"Lernen", "Lesen", "Sport", "Arbeit"}
    }
};

DisplayManager::DisplayManager() noexcept : _u8g2(U8G2_R0, U8X8_PIN_NONE) {}

void DisplayManager::begin() {
    Wire.begin(Config::Pins::OLED_SDA, Config::Pins::OLED_SCL);

    _u8g2.begin();
    _u8g2.clearBuffer();
    _u8g2.sendBuffer();
    _u8g2.setFontPosTop();
    _needsRedraw = true;
}

const char* DisplayManager::getActivityText(PomodoroActivity act) const {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    uint8_t actIdx = static_cast<uint8_t>(act);
    if (actIdx >= 4) actIdx = 3;
    return LOCALES[langIdx].activities[actIdx];
}

void DisplayManager::nextLanguage() noexcept {
    uint8_t current = static_cast<uint8_t>(_currentLanguage);
    _currentLanguage = static_cast<Language>((current + 1) % static_cast<uint8_t>(Language::COUNT));
    _needsRedraw = true;
}

void DisplayManager::previousLanguage() noexcept {
    uint8_t current = static_cast<uint8_t>(_currentLanguage);
    if (current == 0) {
        _currentLanguage = static_cast<Language>(static_cast<uint8_t>(Language::COUNT) - 1);
    } else {
        _currentLanguage = static_cast<Language>(current - 1);
    }
    _needsRedraw = true;
}

void DisplayManager::update(
    SensorManager::ComfortStatus comfort,
    float temperature,
    float humidity,
    uint8_t waterCount,
    bool isMuted,
    uint8_t workMinutes,
    uint8_t breakMinutes,
    PomodoroActivity activity,
    uint16_t currentTimerSeconds,
    bool isBreakActive
) {
    uint32_t now = millis();
    
    if (!_needsRedraw && (now - _lastFrameTime < 50)) {
        return;
    }

    _lastFrameTime = now;
    _needsRedraw = false;

    _u8g2.clearBuffer();

    if (_currentScreen != Screen::LANGUAGE_SELECTION) {
        drawWaterBar(waterCount);
    }

    switch (_currentScreen) {
        case Screen::LANGUAGE_SELECTION:
            drawLanguageSelectScreen();
            break;
        case Screen::MAIN_CLOCK:
            drawMainClockScreen(isMuted);
            break;
        case Screen::TEMPERATURE_HUMIDITY:
            drawTempHumScreen(comfort, temperature, humidity);
            break;
        case Screen::POMODORO_CONFIG:
            drawPomodoroConfigScreen(workMinutes, breakMinutes, activity, 0);
            break;
        case Screen::POMODORO_RUN:
            drawPomodoroTimerScreen(currentTimerSeconds, activity, isBreakActive);
            break;
    }

    _u8g2.sendBuffer();
}

void DisplayManager::drawWaterBar(uint8_t count) {
    if (count > 8) count = 8;

    _u8g2.drawVLine(112, 0, 64);

    _u8g2.setFont(u8g2_font_micro_tr);
    _u8g2.drawStr(114, 2, "H2O");

    for (uint8_t i = 0; i < 8; ++i) {
        uint8_t y = 54 - (i * 6);
        if (i < count) {
            _u8g2.drawBox(115, y, 10, 4);
        } else {
            _u8g2.drawFrame(115, y, 10, 4);
        }
    }
}

// initial version of the draw functions, to be improved with better graphics and layout

void DisplayManager::drawLanguageSelectScreen() {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    const Translations& loc = LOCALES[langIdx];

    _u8g2.setFont(u8g2_font_6x12_tr);
    _u8g2.drawStr(15, 2, loc.titleLang);
    _u8g2.drawHLine(0, 15, 128);

    for (uint8_t i = 0; i < static_cast<uint8_t>(Language::COUNT); ++i) {
        uint8_t y = 20 + (i * 14);
        
        if (i == langIdx) {
            _u8g2.drawBox(10, y - 1, 108, 13);
            _u8g2.setDrawColor(0);
            _u8g2.drawStr(15, y, LOCALES[i].langName);
            _u8g2.setDrawColor(1);
        } else {
            _u8g2.drawStr(15, y, LOCALES[i].langName);
        }
    }
}

void DisplayManager::drawMainClockScreen(bool isMuted) {
    if (isMuted) {
        _u8g2.setFont(u8g2_font_micro_tr);
        _u8g2.drawStr(2, 2, "[MUTE]");
    }

    _u8g2.setFont(u8g2_font_logisoso24_tn);
    _u8g2.drawStr(5, 20, "12:45"); 

    _u8g2.setFont(u8g2_font_6x12_tr);
    _u8g2.drawStr(90, 36, "30");
}


void DisplayManager::drawTempHumScreen(SensorManager::ComfortStatus comfort, float temp, float hum) {
    _u8g2.setFont(u8g2_font_6x12_tr);

    char buf[16];
    snprintf(buf, sizeof(buf), "T: %.1f C", temp);
    _u8g2.drawStr(2, 4, buf);

    snprintf(buf, sizeof(buf), "H: %.0f %%", hum);
    _u8g2.drawStr(2, 18, buf);

    _u8g2.drawHLine(0, 32, 112);

    _u8g2.drawDisc(25, 48, 10, U8G2_DRAW_UPPER_RIGHT | U8G2_DRAW_UPPER_LEFT);
    _u8g2.drawCircle(37, 46, 3); // Głowa

    _u8g2.setFont(u8g2_font_micro_tr);
    if (comfort == SensorManager::ComfortStatus::OPTIMAL) {
        _u8g2.drawStr(50, 44, "Czuje sie super!");
    } else if (comfort == SensorManager::ComfortStatus::TOO_HOT_OR_HUMID) {
        _u8g2.drawStr(50, 44, "Za goraco!");
    } else {
        _u8g2.drawStr(50, 44, "Zimno mi!");
    }
}

void DisplayManager::drawPomodoroConfigScreen(uint8_t workMin, uint8_t breakMin, PomodoroActivity activity, uint8_t selectedField) {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    const Translations& loc = LOCALES[langIdx];

    _u8g2.setFont(u8g2_font_micro_tr);
    _u8g2.drawStr(2, 2, loc.titlePomodoro);
    _u8g2.drawHLine(0, 11, 112);

    _u8g2.setFont(u8g2_font_6x12_tr);

    char buf[16];
    snprintf(buf, sizeof(buf), "%s %d m", loc.workTime, workMin);
    _u8g2.drawStr(2, 15, buf);

    snprintf(buf, sizeof(buf), "%s %d m", loc.breakTime, breakMin);
    _u8g2.drawStr(2, 30, buf);

    snprintf(buf, sizeof(buf), "%s %s", loc.activity, getActivityText(activity));
    _u8g2.drawStr(2, 45, buf);
}

void DisplayManager::drawPomodoroTimerScreen(uint16_t remainingSeconds, PomodoroActivity activity, bool isBreak) {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    const Translations& loc = LOCALES[langIdx];

    _u8g2.setFont(u8g2_font_6x12_tr);
    _u8g2.drawStr(2, 2, isBreak ? loc.statusBreak : loc.statusFocus);
    _u8g2.drawStr(70, 2, getActivityText(activity));

    _u8g2.drawHLine(0, 15, 112);

    uint8_t mins = remainingSeconds / 60;
    uint8_t secs = remainingSeconds % 60;
    char timeStr[9];
    snprintf(timeStr, sizeof(timeStr), "%02d:%02d", mins, secs);

    _u8g2.setFont(u8g2_font_logisoso22_tn);
    _u8g2.drawStr(12, 24, timeStr);
}