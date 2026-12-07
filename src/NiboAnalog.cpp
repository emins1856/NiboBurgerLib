#include "NiboRoboLibBurger.h"
#include "niboburger/base.h"
#include "niboburger/key.h"

void NiboBurger::beginAnalog()
{
    analog_init();
}

bool NiboBurger::analogUpdated()
{
    return analog_has_update();
}

uint8_t NiboBurger::buttons()
{
    return key_get_state();
}

char NiboBurger::readButtonEvent()
{
    return key_get_char();
}

uint16_t NiboBurger::readAnalog(uint8_t channel, uint8_t mode)
{
    if (channel >= ANALOG_CNT) {
        return 0;
    }
    return analog_getValueExt(channel, mode);
}

uint16_t NiboBurger::batteryMillivolts()
{
    return nibo_getMillivolt();
}

bool NiboBurger::batteryBelow(uint16_t minimumMillivolts)
{
    uint16_t millivolts = batteryMillivolts();
    return millivolts != 0 && millivolts < minimumMillivolts;
}
