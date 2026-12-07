#include <NiboBurgerLib.h>

void setup()
{
    NiboBurger::beginLeds();
    NiboBurger::beginAnalog();
}

void loop()
{
    using namespace NiboBurger;
    const uint8_t state = buttons();
    if (state & ButtonsUnstable) {
        return;
    }

    // LEDs 1 to 3 follow the buttons. LED 4 indicates an idle keypad.
    setLeds(state & ButtonA, state & ButtonB, state & ButtonC, state == 0);
}
