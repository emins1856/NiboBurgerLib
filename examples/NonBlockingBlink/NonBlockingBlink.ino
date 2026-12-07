#include <NiboBurgerLib.h>

unsigned long lastChange;

void setup()
{
    NiboBurger::beginLeds();
    lastChange = millis();
}

void loop()
{
    const unsigned long now = millis();
    // Unsigned subtraction also works when millis() wraps around.
    if (now - lastChange >= 500) {
        lastChange = now;
        NiboBurger::toggleLed(1);
    }
}
