# NIBO Burger board support 0.3.0

Extract this archive into the Arduino sketchbook. The resulting path must be
hardware/nibo/avr/boards.txt inside the sketchbook. Install Arduino AVR Boards
1.8.6 in Boards Manager, restart Arduino IDE 2.x and select NIBO Burger
(ATmega16A, 15 MHz). Install the NiboBurgerLib library ZIP separately.

Select USBasp and use Upload Using Programmer to write flash over USB. See the
library programming guide for existing firmware and calibration considerations.

## Source and licence notices

The core, variant and original platform recipes derive from the arduino16
directory of NiboRoboLib 3.6. The original source distribution is available
from https://download.nicai-systems.com/nibo/niborobolib_306.tgz.

- The Arduino/Wiring core source files carry LGPL notices, version 2.1 or later.
  See COPYING.LESSER. Original copyright and permission notices remain in place.
- CDC.cpp, HID.cpp, USBCore.cpp, USBCore.h and USBDesc.h carry Peter Barrett's
  permissive notices. Udp.h retains Bjoern Hartmann's MIT licence notice.
- The NIBO Burger variant is BSD-licensed by Nils Springob and nicai-systems.
  See LICENSE-nicai.txt and the header in variants/niboburger/pins_arduino.h.
- In this December 2026 release, wiring.c and timer0_time.h implement a
  dedicated Timer0 timebase for 15 MHz, and WInterrupts.c dispatches external
  interrupts with odometry ownership. main.cpp drops the legacy compile-info
  diagnostic and its version header dependency. Platform recipes are adapted
  from platform_167.txt with board metadata and a USBasp flash-only recipe.

The full core source is supplied. The compiler, AVRDUDE, USB drivers, programmer
firmware and compiled robot firmware are separate from this source package.

