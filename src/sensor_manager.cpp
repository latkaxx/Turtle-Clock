#include "sensor_manager.h"
#include <DHT.h>

static DHT* dhtSensor = nullptr;

SensorManager::SensorManager(uint8_t pin) noexcept : _pin(pin) {}

void SensorManager::begin() {
    if (_pin != 255) {
        if (dhtSensor != nullptr) {
            delete dhtSensor;
        }
        dhtSensor = new DHT(_pin, DHT11);
        dhtSensor->begin();
    }
}

void SensorManager::update() {
    const uint32_t currentTime = millis();

    if (currentTime - _lastReadTime >= READ_INTERVAL_MS) {
        _lastReadTime = currentTime;

        if (dhtSensor == nullptr) return;

        const float newTemp = dhtSensor->readTemperature();
        const float newHum = dhtSensor->readHumidity();

        if (isnan(newTemp) || isnan(newHum)) {
            _status = ComfortStatus::SENSOR_ERROR;
            return;
        }

        _temperature = newTemp;
        _humidity = newHum;

        evaluateComfort();
    }
}

void SensorManager::evaluateComfort() {
    if (_temperature > 24.0f || _humidity > 65.0f) {
        _status = ComfortStatus::TOO_HOT_OR_HUMID;
    }

    else if (_temperature < 18.0f || _humidity < 35.0f) {
        _status = ComfortStatus::TOO_COLD_OR_DRY;
    }

    else {
        _status = ComfortStatus::OPTIMAL;
    }
}
