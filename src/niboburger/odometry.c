/*  BSD-License:

Copyright (c) 2007 by Nils Springob, nicai-systems, Germany

All rights reserved.

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

  * Redistributions of source code must retain the above copyright notice,
    this list of conditions and the following disclaimer.
  * Redistributions in binary form must reproduce the above copyright notice,
    this list of conditions and the following disclaimer in the documentation
    and/or other materials provided with the distribution.
  * Neither the name nicai-systems nor the names of its contributors may be
    used to endorse or promote products derived from this software without
    specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

/*! @file    odometry.c
 *  @brief   Zählung der Ticks für die Radumdrehungen
 *  @author  Nils Springob (nils.springob@nicai-systems.com)
 *  @date    2015-03-31
 */

#include <avr/interrupt.h>
#include <util/atomic.h>
#include "niboburger/iodefs.h"

#ifdef __cplusplus
extern "C" {
#endif


volatile int8_t odometry_pid_left;  // obsolete
volatile int8_t odometry_pid_right; // obsolete

volatile int16_t odometry_left;
volatile int16_t odometry_right;
int16_t odometry_usr_left;
int16_t odometry_usr_right;

void nibo_enable_odometry_interrupts(void);

void odometry_init() {
  set_output_groupbitval(IO_MOTOR, DIR_LEFT, 0);
  set_output_groupbitval(IO_MOTOR, DIR_RIGHT, 1);

  nibo_enable_odometry_interrupts();
}


void odometry_reset() {
  ATOMIC_C90_BEGIN()
  odometry_usr_left = odometry_left;
  odometry_usr_right = odometry_right;
  ATOMIC_C90_END()
}


void odometry_resetLeft() {
  ATOMIC_C90_BEGIN()
  odometry_usr_left = odometry_left;
  ATOMIC_C90_END()
}


void odometry_resetRight() {
  ATOMIC_C90_BEGIN()
  odometry_usr_right = odometry_right;
  ATOMIC_C90_END()
}


int16_t odometry_getLeft(uint8_t reset) {
  int16_t res;
  ATOMIC_C90_BEGIN()
  res = (int16_t)((uint16_t)odometry_left - (uint16_t)odometry_usr_left);
  if (reset) {
    odometry_usr_left = odometry_left;
  }
  ATOMIC_C90_END()
  return res;
}


int16_t odometry_getRight(uint8_t reset) {
  int16_t res;
  ATOMIC_C90_BEGIN()
  res = (int16_t)((uint16_t)odometry_right - (uint16_t)odometry_usr_right);
  if (reset) {
    odometry_usr_right = odometry_right;
  }
  ATOMIC_C90_END()
  return res;
}



void nibo_odometry_left_edge(void) {
  int8_t step = get_output_groupbit(IO_MOTOR, DIR_LEFT) ? -1 : 1;
  odometry_pid_left = (int8_t)(odometry_pid_left + step);
  odometry_left = (int16_t)((uint16_t)odometry_left + step);
}


void nibo_odometry_right_edge(void) {
  int8_t step = get_output_groupbit(IO_MOTOR, DIR_RIGHT) ? 1 : -1;
  odometry_pid_right = (int8_t)(odometry_pid_right + step);
  odometry_right = (int16_t)((uint16_t)odometry_right + step);
}


#ifdef __cplusplus
} // extern "C"
#endif

