#pragma once
#include <T12M5UI.h>
#include "T12SensorManager.h"

class T12SensorScreen : public T12CustomScreen
{
public:
    T12SensorScreen(T12M5UI &ui, T12SensorManager &manager, const String &backScreenId = "app")
        : T12CustomScreen(ui, "Sensors", backScreenId), _manager(manager) {}

protected:
    void drawCustom(T12App &app, LovyanGFX &gfx) override;

private:
    T12SensorManager &_manager;
};
