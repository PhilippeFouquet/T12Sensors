#pragma once
#include <Arduino.h>
#include <T12Iot.h>
#include <functional>
#include <vector>
#include "T12SensorModel.h"

class T12SensorManager
{
public:
    using SampleCallback = std::function<void(T12App &, const std::vector<T12Sensor *> &)>;

    void addSensor(T12Sensor *sensor);
    void begin(T12App &app);
    bool update(T12App &app); // Returns true on each completed sample cycle
    bool sampleNow(T12App &app);

    void setCsvPath(const char *path) { _csvPath = path; }
    void onSample(SampleCallback cb) { _onSample = cb; }

    const std::vector<T12Sensor *> &sensors() const { return _sensors; }
    const T12Channel *findChannel(const String &channelId) const;
    bool hasAnyAlert() const;

private:
    void logCsvRow(T12App &app);

    std::vector<T12Sensor *> _sensors;
    const char *_csvPath = "/data/sensors.csv";
    unsigned long _lastSampleMs = 0;
    SampleCallback _onSample;
};
