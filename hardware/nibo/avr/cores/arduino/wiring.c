/* 2026-12-07: NIBO Burger board adaptation. GNU LGPL 2.1 or later. See ../../NOTICE.md. */
/*
 * NIBO Burger timebase, adapted from Arduino wiring.c.
 * Copyright (c) 2005-2006 David A. Mellis
 * Distributed under the GNU Lesser General Public License,
 * version 2.1 or (at your option) any later version.
 * Provided without warranty, including merchantability or fitness
 * for a particular purpose. See the GNU LGPL for details.
 */
#include "wiring_private.h"
#include "timer0_time.h"

#include <util/atomic.h>
#include <util/delay_basic.h>

#if !defined(__AVR_ATmega16__) || F_CPU != 15000000UL
#error This timebase requires the ATmega16 target at 15 MHz.
#endif

static volatile uint32_t elapsed_millis;
static volatile uint16_t phase_cycles;

ISR(TIMER0_OVF_vect)
{
    uint32_t ms = elapsed_millis;
    uint16_t phase = phase_cycles;
    timer0_advance(&ms, &phase);
    elapsed_millis = ms;
    phase_cycles = phase;
}

unsigned long millis(void)
{
    uint32_t ms;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        ms = elapsed_millis;
    }
    return ms;
}

unsigned long micros(void)
{
    uint32_t ms;
    uint16_t phase;
    uint8_t counter;
    uint8_t pending;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        ms = elapsed_millis;
        phase = phase_cycles;
        counter = TCNT0;
        pending = TIFR & _BV(TOV0);
        if (pending) {
            counter = TCNT0;
        }
    }
    if (pending) {
        timer0_advance(&ms, &phase);
    }
    return timer0_to_micros(ms, phase, counter);
}

void delay(unsigned long ms)
{
    uint32_t start = micros();
    while (ms > 0) {
        yield();
        if ((uint32_t)(micros() - start) >= 1000) {
            --ms;
            start += 1000;
        }
    }
}

void delayMicroseconds(unsigned int us)
{
    // The AVR loop costs four cycles per iteration, except for its last branch.
    // Chunking keeps the loop count within 16 bits for the full Arduino argument.
    while (us >= 16384U) {
        _delay_loop_2(61440U);
        us -= 16384U;
    }
    if (us != 0) {
        _delay_loop_2((uint32_t)us * 15U / 4U);
    }
}

void init(void)
{
    TCNT0 = 0;
    TIFR = _BV(TOV0);
    TCCR0 = _BV(CS01) | _BV(CS00);
    TIMSK |= _BV(TOIE0);

    // 15 MHz / 128 = 117187.5 Hz. Clients may configure the ADC later.
    ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1) | _BV(ADPS0);
    UCSRB = 0;
    sei();
}

// Legacy motor code still calls this hook. Timer0 owns Arduino time.
void arduino_increment_time_isr(uint8_t milliseconds, uint16_t fractions)
{
    (void)milliseconds;
    (void)fractions;
}
