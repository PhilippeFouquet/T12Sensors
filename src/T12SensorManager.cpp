#include "T12SensorManager.h"

void T12SensorManager::addSensor(T12Sensor *sensor)
{
    if (sensor)
        _sensors.push_back(sensor);
}

void T12SensorManager::begin(T12App &app)
{
    for (auto *s : _sensors)
    {
        bool ok = s->begin(app);
        Serial.printf("[SENSOR] %s (%s): %s\n", s->name(), s->id(), ok ? "READY" : "FAILED");
        if (!ok)
        {
            app.storage.log("WARN", String("Sensor init failed: ") + s->name(), app.net.nowString());
        }
    }
    sampleNow(app);
}

bool T12SensorManager::update(T12App &app)
{
    uint32_t intervalMs = app.config.section("sensors").getUInt("sample_interval_sec", 5) * 1000UL;
    if (millis() - _lastSampleMs >= intervalMs)
    {
        return sampleNow(app);
    }
    return false;
}

bool T12SensorManager::sampleNow(T12App &app)
{
    _lastSampleMs = millis();

    for (auto *s : _sensors)
    {
        if (!s->isReady())
        {
            s->begin(app); // Auto-retry offline sensors
        }
        if (s->isReady())
        {
            s->read(app);
        }
    }

    if (app.config.system().getBool("logging_enabled", true))
    {
        logCsvRow(app);
    }

    if (_onSample)
    {
        _onSample(app, _sensors);
    }
    return true;
}

void T12SensorManager::logCsvRow(T12App &app)
{
    if (_sensors.empty())
        return;

    String header = "timestamp";
    String row = app.net.nowString();

    for (const auto *s : _sensors)
    {
        for (const auto &ch : s->channels())
        {
            header += "," + ch.id;
            row += ",";
            row += ch.valid ? String(ch.value, (unsigned int)ch.decimals) : "NaN";
        }
    }
    app.storage.appendCsv(_csvPath, header.c_str(), row);
}

const T12Channel *T12SensorManager::findChannel(const String &channelId) const
{
    for (const auto *s : _sensors)
    {
        for (const auto &ch : s->channels())
        {
            if (ch.id == channelId)
                return &ch;
        }
    }
    return nullptr;
}

bool T12SensorManager::hasAnyAlert() const
{
    for (const auto *s : _sensors)
    {
        for (const auto &ch : s->channels())
        {
            if (ch.isAlert())
                return true;
        }
    }
    return false;
}
