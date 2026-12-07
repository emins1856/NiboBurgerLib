#include "NiboRoboLibBurger.h"

void NiboBurger::beginSurface()
{
    surface_init();
}

uint16_t NiboBurger::readSurface(uint8_t sensor)
{
    return surface_get(sensor);
}

uint32_t NiboBurger::surfaceRgb()
{
    return surface_getColorRGB();
}

uint32_t NiboBurger::surfaceHsv()
{
    return surface_getColorHSV();
}
