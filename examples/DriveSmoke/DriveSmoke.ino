#include <NiboRoboLibBurger.h>

// Lift the wheels before sending m over Serial Monitor.
void setup()
{
    Serial.begin(9600);
    NiboBurger::beginDrive();
    Serial.println(F("Lift wheels. Send m for one 250 ms drive pulse."));
    Serial.println(F("Output columns are left_ticks right_ticks."));
}

void loop()
{
    if (Serial.read() != 'm') {
        return;
    }

    int16_t left, right;
    NiboBurger::readTicks(left, right, true);
    NiboBurger::setMotorPwm(160, 160);
    delay(250);
    NiboBurger::stopMotors();
    delay(100);
    NiboBurger::readTicks(left, right, true);
    Serial.print(left);
    Serial.print(' ');
    Serial.println(right);
    // Discard only the bytes already waiting when the pulse ended.
    for (int pending = Serial.available(); pending > 0; --pending) {
        Serial.read();
    }
}
