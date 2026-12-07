#include <NiboRoboLibBurger.h>

void setup()
{
    NiboBurger::beginSurface();
    Serial.begin(9600);
    Serial.println(F("IR_FL_diff\tSurface_C\tRGB_hex"));
}

void loop()
{
    Serial.print(NiboBurger::readAnalog(ANALOG_FL, ANALOG_DIFFERENTIAL));
    Serial.print('\t');
    Serial.print(NiboBurger::readSurface(SURFACE_C));
    Serial.print('\t');
    Serial.println(NiboBurger::surfaceRgb(), HEX);
    delay(100);
}
