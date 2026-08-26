#pragma once
#include <cstdint>

namespace Config {

    namespace Pins {
        //DHT11
        constexpr uint8_t DHT = 0;

        //Buzzer
        constexpr uint8_t BUZZER = 1;

        //OLED (I2C)
        constexpr uint8_t OLED_SDA = 2;
        constexpr uint8_t OLED_SCL = 3;

        //Switches
        constexpr uint8_t SW1 = 4;
        constexpr uint8_t SW2 = 5;
        constexpr uint8_t SW3 = 6;
        constexpr uint8_t SW4 = 7;
    }

    namespace Display {
        constexpr uint16_t WIDTH = 128;
        constexpr uint16_t HEIGHT = 64;
        constexpr int8_t RESET_PIN = -1;
        constexpr uint8_t I2C_ADDRESS = 0x3C;
    }
}