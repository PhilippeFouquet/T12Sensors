#pragma once
#include <Arduino.h>
#include <T12Iot.h>
#include <cmath>
#include <vector>

struct T12Channel
{
    String id;    // CSV column id (e.g., "ch4_pct", "gas_vol_ml")
    String label; // Display label (e.g., "Methane", "Gas Volume")
    String unit;  // Unit string (e.g., "%", "mL")
    float value = NAN;
    float minAlert = NAN;
    float maxAlert = NAN;
    uint8_t decimals = 1;
    bool valid = false;

    bool isAlert() const
    {
        if (!valid || std::isnan(value))
            return false;
        if (!std::isnan(minAlert) && value < minAlert)
            return true;
        if (!std::isnan(maxAlert) && value > maxAlert)
            return true;
        return false;
    }
};

class T12Sensor
{
public:
    virtual ~T12Sensor() = default;
    virtual const char *id() const = 0;
    virtual const char *name() const = 0;

    virtual bool begin(T12App &app) = 0;
    virtual bool read(T12App &app) = 0;

    bool isReady() const { return _ready; }
    const std::vector<T12Channel> &channels() const { return _channels; }

protected:
    bool _ready = false;
    std::vector<T12Channel> _channels;
};
