/*#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>*/
#include "time.h"
#include "config.h"
#include "display_manager.h"
#include "sensor_manager.h"
#include "buzzer_manager.h"
#include "buttons_manager.h"
#include "network_manager.h"
#include "wifi_pass.h"

DisplayManager display; 
ButtonManager buttons(
        Config::Pins::SW1,
        Config::Pins::SW2,
        Config::Pins::SW3,
        Config::Pins::SW4
    );
ManualTime manualTime;
Field currentField = Field::HOURS;
SensorManager sensor(Config::Pins::DHT);

unsigned long screenStartTime = 0;
struct tm timeinfo;
Network network(
    WIFI_SSID,
    WIFI_PASS,
    HOTSPOT_SSID,
    HOTSPOT_PASS
);

void setup() {
    Serial.begin(115200);
    delay(1000);

    display.begin();

    buttons.begin();

    network.begin();

    sensor.begin();
}


void loop() {
    ButtonManager::ButtonEvent action = buttons.update();

    getLocalTime(&timeinfo, 0);
    network.update();
    sensor.update();

    display.update(
        false,
        timeinfo,
        network.getState(),
        manualTime.getTime(),
        sensor.getTemperature(),
        sensor.getHumidity(),
        sensor.getComfortStatus()
    );

    auto screen = display.getCurrentScreen();

    if (screen == DisplayManager::Screen::LANGUAGE_SELECTION) {
        if (action.event == ButtonManager::Event::Click &&
            action.button == ButtonManager::ButtonId::SW2) {
            display.previousLanguage();
        }
        else if (action.event == ButtonManager::Event::Click &&
                 action.button == ButtonManager::ButtonId::SW3) {
            display.nextLanguage();
        }
        else if (action.event == ButtonManager::Event::Click &&
                 action.button == ButtonManager::ButtonId::SW4) {
            display.setScreen(DisplayManager::Screen::CONNECTION);
            screenStartTime = millis();
        }
    }

    else if (screen == DisplayManager::Screen::CONNECTION) {
        if (network.getState() == Network::State::CONNECTED) {
            if (millis() - screenStartTime >= 3000) {
                screenStartTime = millis();
                display.setScreen(DisplayManager::Screen::WELCOME);
            }
        }
        else if (network.getState() == Network::State::OFFLINE) {
            display.setScreen(DisplayManager::Screen::MANUAL_TIME);
        }
    }

    else if (screen == DisplayManager::Screen::MANUAL_TIME) {
        if (currentField == Field::HOURS) {
            if (action.event == ButtonManager::Event::Click &&
                action.button == ButtonManager::ButtonId::SW2) {
                manualTime.increaseHour();
            }
            else if (action.event == ButtonManager::Event::Click &&
                     action.button == ButtonManager::ButtonId::SW3) {
                manualTime.decreaseHour();
            }
            else if (action.event == ButtonManager::Event::Click &&
                     action.button == ButtonManager::ButtonId::SW4) {
                currentField = Field::MINUTES;
            }
        }

        else if (currentField == Field::MINUTES) {
            if (action.event == ButtonManager::Event::Click &&
                action.button == ButtonManager::ButtonId::SW2) {
                manualTime.increaseMinutes();
            }
            else if (action.event == ButtonManager::Event::Click &&
                     action.button == ButtonManager::ButtonId::SW3) {
                manualTime.decreaseMinutes();
            }
            else if (action.event == ButtonManager::Event::Click &&
                     action.button == ButtonManager::ButtonId::SW1) {
                currentField = Field::HOURS;
            }
            else if (action.event == ButtonManager::Event::Click &&
                     action.button == ButtonManager::ButtonId::SW4) {
                ManualTime::Time time = manualTime.getTime();

                timeinfo.tm_hour = time.hours;
                timeinfo.tm_min = time.minutes;
                timeinfo.tm_sec = 0;

                struct timeval tv;
                tv.tv_sec = mktime(&timeinfo);
                tv.tv_usec = 0;

                settimeofday(&tv, nullptr);

                screenStartTime = millis();
                display.setScreen(DisplayManager::Screen::WELCOME);
            }
        }
    }

    else if (screen == DisplayManager::Screen::WELCOME) {
        if (millis() - screenStartTime >= 3000) {
            display.setScreen(DisplayManager::Screen::MAIN_CLOCK);
        }
    }

    screen = display.getCurrentScreen();

    bool isBasicScreen =
        screen == DisplayManager::Screen::MAIN_CLOCK ||
        screen == DisplayManager::Screen::TEMPERATURE_HUMIDITY;
        // screen == DisplayManager::Screen::POMODORO_RUN ||
        // screen == DisplayManager::Screen::SPOTIFY;

    if (isBasicScreen && action.event == ButtonManager::Event::Click) {
        switch (action.button) {
            case ButtonManager::ButtonId::SW1:
                display.setScreen(DisplayManager::Screen::MAIN_CLOCK);
                break;

            case ButtonManager::ButtonId::SW2:
                display.setScreen(DisplayManager::Screen::TEMPERATURE_HUMIDITY);
                break;

            case ButtonManager::ButtonId::SW3:
                //TO-DO
                break;

            case ButtonManager::ButtonId::SW4:
                //TO-DO
                break;

            default:
                break;
        }
    }
}
