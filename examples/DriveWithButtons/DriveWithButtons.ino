#include <NiboBurgerLib.h>

using namespace NiboBurger;

constexpr int16_t PulsePwm = 160;
constexpr unsigned long PulseMs = 200;
unsigned long started;
uint8_t activeButton;
bool armed;

void setup()
{
    // Lift both wheels before powering the robot.
    beginDrive();
    beginLeds();
    beginAnalog();
}

void loop()
{
    const uint8_t state = buttons();
    const unsigned long now = millis();
    if (activeButton) {
        if (state != activeButton || now - started >= PulseMs) {
            stopMotors();
            setLed(1, false);
            activeButton = 0;
        }
        return;
    }

    if (state == 0) {
        armed = true;
        return;
    }
    if (!armed || (state != ButtonA && state != ButtonB && state != ButtonC)) {
        return;
    }

    // A drives forward, B reverses and C turns. Release to arm another pulse.
    armed = false;
    activeButton = state;
    started = now;
    setMotorPwm(state == ButtonA ? PulsePwm : -PulsePwm,
                state == ButtonB ? -PulsePwm : PulsePwm);
    setLed(1, true);
}
