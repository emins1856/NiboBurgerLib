/* 2026-12-07: NIBO Burger board adaptation. GNU LGPL 2.1 or later. See ../../NOTICE.md. */
/*
 * ATmega16 adaptation of the Wiring external interrupt API.
 * Copyright (c) 2004-05 Hernando Barragan
 * Modified 24 November 2006 by David A. Mellis
 * Modified 1 August 2010 by Mark Sproul
 * Licensed under the GNU LGPL, version 2.1 or later.
 */
#include "wiring_private.h"
#include <util/atomic.h>

// A weak reference does not pull the drive module out of the library archive.
extern void nibo_odometry_left_edge(void) __attribute__((weak));
extern void nibo_odometry_right_edge(void) __attribute__((weak));
static volatile voidFuncPtr callbacks[3];

static bool interrupt_available(uint8_t number)
{
    // Once linked, odometry owns PD2/PD3 even before beginDrive().
    return number == 2 || (number < 2 && !nibo_odometry_left_edge);
}

void nibo_enable_odometry_interrupts(void)
{
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        MCUCR |= _BV(ISC11) | _BV(ISC10) | _BV(ISC01) | _BV(ISC00);
        GIFR = _BV(INTF1) | _BV(INTF0);
        GICR |= _BV(INT1) | _BV(INT0);
    }
}

void attachInterrupt(uint8_t number, voidFuncPtr callback, int mode)
{
    if (!interrupt_available(number) || !callback || mode < LOW || mode > RISING ||
        (number == 2 && mode != FALLING && mode != RISING)) {
        return;
    }
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        uint8_t mask = number == 2 ? _BV(INT2) : (_BV(INT0) << number);
        GICR &= (uint8_t)~mask;
        if (number == 2) {
            MCUCSR = (MCUCSR & ~_BV(ISC2)) | (mode == RISING ? _BV(ISC2) : 0);
        } else {
            uint8_t shift = number * 2;
            MCUCR = (MCUCR & ~(3U << shift)) | ((uint8_t)mode << shift);
        }
        GIFR = mask; // Interrupt flags clear on a write of one.
        callbacks[number] = callback;
        GICR |= mask;
    }
}

void detachInterrupt(uint8_t number)
{
    if (!interrupt_available(number)) {
        return;
    }
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        GICR &= (uint8_t)~(number == 2 ? _BV(INT2) : (_BV(INT0) << number));
        callbacks[number] = 0;
    }
}

ISR(INT0_vect)
{
    if (nibo_odometry_left_edge) {
        nibo_odometry_left_edge();
    } else if (callbacks[0]) {
        callbacks[0]();
    }
}

ISR(INT1_vect)
{
    if (nibo_odometry_right_edge) {
        nibo_odometry_right_edge();
    } else if (callbacks[1]) {
        callbacks[1]();
    }
}

ISR(INT2_vect)
{
    if (callbacks[2]) callbacks[2]();
}
