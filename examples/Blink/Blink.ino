#include <NiboBurgerLib.h>

void setup()
{
    NiboBurger::beginLeds();
}

void loop()
{
    NiboBurger::setLed(1, true);
    delay(500);
    NiboBurger::setLed(1, false);
    delay(500);
}
