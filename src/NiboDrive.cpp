#include "NiboRoboLibBurger.h"
#include "niboburger/motpid.h"
#include "niboburger/motpwm.h"
#include "niboburger/odometry.h"
#include <util/atomic.h>

void NiboBurger::beginDrive()
{
    static bool initialized;
    if (initialized) {
        return;
    }
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        motpwm_init();
        motpwm_stop();
        odometry_init();
        motpid_init();
        initialized = true;
    }
}

void NiboBurger::setMotorPwm(int16_t left, int16_t right)
{
    motpid_setPwm(left, right);
}

void NiboBurger::stopMotors()
{
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        motpid_release();
        motpwm_stop();
    }
}

void NiboBurger::readTicks(int16_t &left, int16_t &right, bool reset)
{
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        left = odometry_getLeft(reset);
        right = odometry_getRight(reset);
    }
}
