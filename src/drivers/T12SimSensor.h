#pragma once
#include "T12SensorModel.h"

class T12SimSensor : public T12Sensor
{
public:
    const char *id() const override { return "sim_biogas"; }
    const char *name() const override { return "Biogas Mock"; }

    bool begin(T12App &app) override
    {
        _channels = {
            {"ch4_pct", "Methane (CH4)", "%", 58.0f, NAN, 75.0f, 1, true},
            {"gas_vol_ml", "Gas Produced", "mL", 0.0f, NAN, NAN, 0, true}};
        _ready = true;
        return true;
    }

    bool read(T12App &app) override
    {
        // Simulated methane concentration around 58% +/- 3%
        float ch4 = constrain(_channels[0].value + (random(-15, 16) / 10.0f), 45.0f, 80.0f);
        // Simulated cumulative gas production (+15 to +45 mL per sample)
        float vol = _channels[1].value + random(15, 46);

        _channels[0].value = ch4;
        _channels[0].valid = true;

        _channels[1].value = vol;
        _channels[1].valid = true;
        return true;
    }
};
