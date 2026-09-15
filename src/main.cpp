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
unsigned long welcomeScreenStartTime = 0;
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
}

void loop() {
    ButtonManager::ButtonEvent action = buttons.update();
    getLocalTime(&timeinfo);
    display.update(
        false,
        timeinfo,
        network.getState()
    );
    if (display.getCurrentScreen() == DisplayManager::Screen::LANGUAGE_SELECTION) {
        if (action.event == ButtonManager::Event::Click && action.button == ButtonManager::ButtonId::SW2) {
            display.previousLanguage();
        }
        else if (action.event == ButtonManager::Event::Click && action.button == ButtonManager::ButtonId::SW3) {
            display.nextLanguage();
        }
        else if (action.event == ButtonManager::Event::Click && action.button == ButtonManager::ButtonId::SW4) {
            display.setScreen(DisplayManager::Screen::WELCOME);
            welcomeScreenStartTime = millis();
            }
        }
        else if (display.getCurrentScreen() == DisplayManager::Screen::WELCOME) {
            if (millis() - welcomeScreenStartTime >= 3000) {
                display.setScreen(DisplayManager::Screen::MAIN_CLOCK);
            }
        }
}