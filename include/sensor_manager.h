#pragma once

#include <Arduino.h>

class SensorManager {
public:
    // to rethink
    enum class ComfortStatus : uint8_t {
        OPTIMAL,
        TOO_HOT_OR_HUMID,
        TOO_COLD_OR_DRY,
        SENSOR_ERROR
    };

    explicit SensorManager(uint8_t pin) noexcept;

    void begin();
    void update();

    [[nodiscard]] float getTemperature() const noexcept { return _temperature; }
    [[nodiscard]] float getHumidity() const noexcept { return _humidity; }
    [[nodiscard]] ComfortStatus getComfortStatus() const noexcept { return _status; }

private:
    uint8_t _pin{255};
    float _temperature{0.0f};
    float _humidity{0.0f};
    ComfortStatus _status{ComfortStatus::OPTIMAL};

    uint32_t _lastReadTime{0};
    static constexpr uint32_t READ_INTERVAL_MS{2000};

    void evaluateComfort();
};