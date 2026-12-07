#include <NiboRoboLibBurger.h>

void setup()
{
    NiboBurger::beginLeds();
    NiboBurger::beginAnalog();
    Serial.begin(9600);
}

void loop()
{
    char event = NiboBurger::readButtonEvent();
    if (event) {
        Serial.println(event);
    }
    uint16_t millivolts = NiboBurger::batteryMillivolts();
    Serial.println(millivolts);
    NiboBurger::setLed(1, millivolts != 0 && millivolts < 3700);
    delay(100);
}
