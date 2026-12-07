/* 2026-12-07: NIBO Burger board adaptation. GNU LGPL 2.1 or later. See ../../NOTICE.md. */
/* Timer0 normal mode, with one tick every 64 CPU cycles. */
#ifndef NIBO_TIMER0_TIME_H
#define NIBO_TIMER0_TIME_H

#include <stdint.h>

enum {
    cycles_per_tick = 64,
    cycles_per_overflow = 256 * cycles_per_tick,
    cycles_per_microsecond = 15,
    cycles_per_millisecond = 1000 * cycles_per_microsecond,
    overflow_remainder = cycles_per_overflow - cycles_per_millisecond
};

static inline void timer0_advance(uint32_t *millis, uint16_t *phase)
{
    uint16_t cycles = *phase + overflow_remainder;
    ++*millis;
    if (cycles >= cycles_per_millisecond) {
        cycles -= cycles_per_millisecond;
        ++*millis;
    }
    *phase = cycles;
}

static inline uint32_t timer0_to_micros(uint32_t millis, uint16_t phase,
                                        uint8_t counter)
{
    uint16_t cycles = phase + (uint16_t)counter * cycles_per_tick;
    return millis * UINT32_C(1000) + cycles / cycles_per_microsecond;
}

#endif
