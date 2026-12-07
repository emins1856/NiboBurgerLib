#ifndef NIBO_ROBO_LIB_BURGER_H
#define NIBO_ROBO_LIB_BURGER_H

#include <stdint.h>
#include "niboburger/analog.h"
#include "niboburger/iodefs.h"
#include "niboburger/led.h"
#include "niboburger/surface.h"

#if !defined(ARDUINO_AVR_NIBOBURGER) || !defined(__AVR_ATmega16__) || F_CPU != 15000000UL
#error Select the ATmega16A NIBO Burger board at 15 MHz.
#endif

namespace NiboBurger {
constexpr uint8_t ButtonA = 0x01;
constexpr uint8_t ButtonB = 0x02;
constexpr uint8_t ButtonC = 0x04;
constexpr uint8_t ButtonsUnstable = 0x80;
constexpr int16_t MaxMotorPwm = 1022;

void beginLeds();
inline void setLed(uint8_t led, bool on)
{
    led_set(led, on);
}
inline void toggleLed(uint8_t led)
{
    led_toggle(led);
}
inline void setLeds(bool first, bool second, bool third, bool fourth)
{
    led_setall(first, second, third, fourth);
}

void beginAnalog();
bool analogUpdated();
uint8_t buttons();
char readButtonEvent();
uint16_t readAnalog(uint8_t channel, uint8_t mode = ANALOG_PASSIVE);
uint16_t batteryMillivolts();
bool batteryBelow(uint16_t minimumMillivolts);

void beginDrive();
void setMotorPwm(int16_t left, int16_t right);
void stopMotors();
void readTicks(int16_t &left, int16_t &right, bool reset = false);

void beginSurface();
uint16_t readSurface(uint8_t sensor);
uint32_t surfaceRgb();
uint32_t surfaceHsv();
}

#endif

