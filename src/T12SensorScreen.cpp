#include "T12SensorScreen.h"

void T12SensorScreen::drawCustom(T12App &app, LovyanGFX &gfx)
{
    int w = gfx.width();
    int maxY = footerBtnY(gfx) - 6;
    int y = 4;

    gfx.setTextSize(1);
    for (const auto *s : _manager.sensors())
    {
        if (y + 14 > maxY)
            break;

        gfx.setTextColor(s->isReady() ? TFT_CYAN : TFT_ORANGE, TFT_BLACK);
        gfx.setCursor(8, y);
        gfx.printf("[%s] %s", s->name(), s->isReady() ? "OK" : "OFFLINE");
        y += 14;

        for (const auto &ch : s->channels())
        {
            if (y + 18 > maxY)
                break;

            uint16_t valColor = !ch.valid ? TFT_DARKGREY : (ch.isAlert() ? TFT_RED : TFT_GREEN);
            gfx.drawRoundRect(8, y, w - 16, 16, 3, TFT_DARKGREY);

            gfx.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
            gfx.setCursor(14, y + 4);
            gfx.print(ch.label);

            gfx.setTextDatum(TR_DATUM);
            gfx.setTextColor(valColor, TFT_BLACK);
            String valStr = ch.valid ? (String(ch.value, (unsigned int)ch.decimals) + " " + ch.unit) : "--";
            gfx.drawString(valStr, w - 14, y + 4);
            gfx.setTextDatum(TL_DATUM);

            y += 19;
        }
        y += 4;
    }
}
