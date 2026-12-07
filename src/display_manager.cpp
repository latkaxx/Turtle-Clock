#include "display_manager.h"
#include <Wire.h>
#include "config.h"
#include "translations.h"

DisplayManager::DisplayManager() noexcept : _u8g2(U8G2_R0, U8X8_PIN_NONE) {}

void DisplayManager::begin() {
    Wire.begin(Config::Pins::OLED_SDA, Config::Pins::OLED_SCL);

    _u8g2.begin();
    _u8g2.enableUTF8Print();
    _u8g2.setFontPosTop();

    _u8g2.clearBuffer();
    _u8g2.sendBuffer();

    _needsRedraw = true;
}

/*const char* DisplayManager::getActivityText(PomodoroActivity act) const {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    uint8_t actIdx = static_cast<uint8_t>(act);
    if (actIdx >= 4) actIdx = 3;
    return LOCALES[langIdx].activities[actIdx];
}*/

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
) {
    uint32_t now = millis();
    
    if (!_needsRedraw && (now - _lastFrameTime < 50)) {
        return;
    }

    _lastFrameTime = now;
    _needsRedraw = false;

    _u8g2.clearBuffer();

    switch (_currentScreen) {
        case Screen::LANGUAGE_SELECTION:
            drawLanguageSelectScreen();
            break;
        case Screen::CONNECTION:
            drawConnectionScreen(networkState);
            break;
        case Screen::MANUAL_TIME:
            drawManualTimeSettingScreen(manualTime);
            break;
        case Screen::WELCOME:
            drawWelcomeScreen();
            break;
        case Screen::MAIN_CLOCK:
            drawMainClockScreen(isMuted, timeinfo);
            break;
        case Screen::TEMPERATURE_HUMIDITY:
            drawTempHumScreen(comfort, temperature, humidity);
            break;
        /*case Screen::POMODORO_CONFIG:
            drawPomodoroConfigScreen(workMinutes, breakMinutes, activity, 0);
            break;
        case Screen::POMODORO_RUN:
            drawPomodoroTimerScreen(currentTimerSeconds, activity, isBreakActive);
            break;*/
    }

    _u8g2.sendBuffer();
}

void DisplayManager::drawCenteredText(const char* text, uint8_t y) {
    uint8_t width = _u8g2.getUTF8Width(text);
    uint8_t x = (128 - width) / 2;
    _u8g2.drawUTF8(x, y, text);
}

/*void DisplayManager::drawWaterBar(uint8_t count) {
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
}*/ //old functionality

// initial version of the draw functions, to be improved with better graphics and layout

void DisplayManager::drawLanguageSelectScreen() {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    const Translations& loc = LOCALES[langIdx];

    _u8g2.setFont(u8g2_font_6x12_me);
    drawCenteredText(loc.titleLang, 2);
    _u8g2.drawHLine(0, 15, 128);

    for (uint8_t i = 0; i < static_cast<uint8_t>(Language::COUNT); ++i) {
        uint8_t y = 20 + (i * 14);
        
        if (i == langIdx) {
            _u8g2.drawBox(10, y - 1, 108, 13);
            _u8g2.setDrawColor(0);
            drawCenteredText(LOCALES[i].langName, y);
            _u8g2.setDrawColor(1);
        } else {
            drawCenteredText(LOCALES[i].langName, y);
        }
    }
}

void DisplayManager::drawWelcomeScreen() {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    const Translations& loc = LOCALES[langIdx];

    _u8g2.setFont(u8g2_font_boutique_bitmap_7x7_t_all);
    drawCenteredText(loc.greetings1, 2);
    drawCenteredText(loc.greetings21, 25);
    drawCenteredText(loc.greetings22, 35);
}

void DisplayManager::drawConnectionScreen(Network::State networkState) {
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    const Translations& loc = LOCALES[langIdx];
    _u8g2.setFont(u8g2_font_6x12_me);

    switch (networkState) {
        case Network::State::CONNECTING_WIFI:
            drawCenteredText(loc.wifiConnectionTry, 20);
            break;
        case Network::State::CONNECTING_HOTSPOT:
            drawCenteredText(loc.hotspotConnectionTry, 20);
            break;
        case Network::State::CONNECTED:
            drawCenteredText(loc.networkConnected, 20);
            break;
        case Network::State::OFFLINE:
            drawCenteredText(loc.networkError, 20);
            break;
    }
}

void DisplayManager::drawManualTimeSettingScreen(ManualTime::Time manualTime) {
    _u8g2.setFont(u8g2_font_6x12_me);
    uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    const Translations& loc = LOCALES[langIdx];
    drawCenteredText(loc.manualTimeSet, 20);
    _u8g2.drawHLine(0, 32, 128);

    char timeString[9];
    snprintf(
        timeString,
        sizeof(timeString),
        "%02d:%02d:00",
        manualTime.hours,
        manualTime.minutes
    );
    
    drawCenteredText(timeString, 40);
}

void DisplayManager::drawMainClockScreen(bool isMuted, const tm& timeinfo) {
    if (isMuted) {
        _u8g2.setFont(u8g2_font_6x12_me);
        _u8g2.drawUTF8(2, 2, "[MUTE]");
    }

    char timeString[9];
    strftime(timeString, sizeof(timeString), "%H:%M:%S", &timeinfo);

    _u8g2.setFont(u8g2_font_logisoso20_tn);
    _u8g2.drawUTF8(10, 25, timeString);
}


void DisplayManager::drawTempHumScreen(SensorManager::ComfortStatus comfort, float temp, float hum) {
    _u8g2.setFont(u8g2_font_6x12_tr);

    char buf[16];
    snprintf(buf, sizeof(buf), "T: %.1f C", temp);
    _u8g2.drawStr(2, 4, buf);

    snprintf(buf, sizeof(buf), "H: %.0f %%", hum);
    _u8g2.drawStr(2, 18, buf);

    _u8g2.drawHLine(0, 32, 112);

    _u8g2.setFont(u8g2_font_micro_tr);
    if (comfort == SensorManager::ComfortStatus::OPTIMAL) {
        _u8g2.drawStr(50, 44, "Perfect!");
    } else if (comfort == SensorManager::ComfortStatus::TOO_HOT_OR_HUMID) {
        _u8g2.drawStr(50, 44, "Too hot!");
    } else if (comfort == SensorManager::ComfortStatus::TOO_COLD_OR_DRY) {
        _u8g2.drawStr(50, 44, "Too cold!"); //text to be changed into cute little turtles!
    } else {
        _u8g2.drawStr(50, 44, "Sensor error!");
    }
    
}


void DisplayManager::drawPomodoroConfigScreen(uint8_t workMin, uint8_t breakMin, uint8_t howManySessions, PomodoroConfig selectedField) {
    //uint8_t langIdx = static_cast<uint8_t>(_currentLanguage);
    //const Translations& loc = LOCALES[langIdx];

    constexpr uint8_t ROW_HEIGHT = 21;
    constexpr uint8_t FIRST_ROW_Y = 1;

    const char* labels[] = {
        "Focus:",
        "Break:",
        "Sessions:" //ADD TO TRANSLATIONS!
    };

    String values[] = {
        String(workMin) + " min",
        String(breakMin) + " min",
        String(howManySessions) + " x"
    };

    for (uint8_t i = 0;
         i < static_cast<uint8_t>(PomodoroConfig::COUNT);
         i++) {

        uint8_t y = FIRST_ROW_Y + i * ROW_HEIGHT;

        bool selected = (i == static_cast<uint8_t>(selectedField));

        if (selected) {
            _u8g2.setDrawColor(1);
            _u8g2.drawBox(0, y, 128, ROW_HEIGHT - 1);
            _u8g2.setDrawColor(0);
        } else {
            _u8g2.setDrawColor(1);
        }

        _u8g2.drawStr(4, y + 14, labels[i]);

        uint8_t valueWidth = _u8g2.getStrWidth(values[i].c_str());

        _u8g2.drawStr(
            124 - valueWidth,
            y + 14,
            values[i].c_str()
        );
    }
    _u8g2.setDrawColor(1);
}
/*void DisplayManager::drawPomodoroConfigScreen(uint8_t workMin, uint8_t breakMin, PomodoroActivity activity, uint8_t selectedField) {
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
}*/