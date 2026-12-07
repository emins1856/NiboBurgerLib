# NiboBurgerLib

NiboBurgerLib is an Arduino-compatible library for programming the NIBO Burger robot using Arduino IDE 2.x. It supports the standard robot with a 15 MHz ATmega16A, 16 KB flash and 1 KB SRAM.

The library provides LED and button control, battery monitoring, signed motor PWM, paired odometry, infrared and surface sensing, and RGB and HSV readings. The original `NIBOburger.h` interface remains available.

## Install

Download the [Arduino library ZIP](https://github.com/emins1856/NiboBurgerLib/releases/download/v0.4.0-preview.1/NiboBurgerLib-Arduino.zip) and [board support ZIP](https://github.com/emins1856/NiboBurgerLib/releases/download/v0.4.0-preview.1/NiboBurger-BoardSupport.zip) from the [preview release](https://github.com/emins1856/NiboBurgerLib/releases/tag/v0.4.0-preview.1).

1. In Arduino IDE 2.x, open **Boards Manager** and install **Arduino AVR Boards 1.8.6**. It supplies the compiler and AVRDUDE.
2. Find your sketchbook location in **File > Preferences**. Extract `NiboBurger-BoardSupport.zip` into that folder. Check that the resulting path is `<sketchbook>/hardware/nibo/avr/boards.txt`. From a GitHub source checkout, you can instead copy its `hardware/nibo` folder into `<sketchbook>/hardware`.
3. Restart the IDE. Choose **Sketch > Include Library > Add .ZIP Library** and select `NiboBurgerLib-Arduino.zip`. For manual installation, extract the library folder to `<sketchbook>/libraries/NiboBurgerLib` with `library.properties` directly inside it.
4. Select **NIBO Burger (ATmega16A, 15 MHz)** in **Tools > Board**. Open **File > Examples > NiboBurgerLib > Blink** and click **Verify**.

Windows users installing from the complete source checkout can copy both components into their sketchbook with `tools/Install.ps1 -Sketchbook <path>`. See [Programming and troubleshooting](docs/Programming.md) for USBasp setup.

## Blink

```cpp
#include <NiboBurgerLib.h>

void setup()
{
    NiboBurger::beginLeds();
}

void loop()
{
    NiboBurger::setLed(1, true);
    delay(500);
    NiboBurger::setLed(1, false);
    delay(500);
}
```

## Examples

| Sketch | Demonstrates |
| --- | --- |
| Blink | LED 1 and Arduino delay |
| NonBlockingBlink | LED toggle with millis() |
| ButtonControlledLEDs | Button state and simultaneous LED updates |
| ButtonsBattery | Button events and battery voltage over UART |
| SensorRead | Front-left IR, center surface and packed RGB over UART |
| DriveSmoke | One short forward pulse and paired odometry over UART |
| DriveWithButtons | Bounded forward, reverse and turn pulses with a button release required between pulses |

All seven sketches compile for the supported board. An earlier Blink build was observed on physical hardware. Physical motor movement, odometry and numerical sensor accuracy still need validation. Lift the wheels before running either motor example.

For API details, shared hardware resources and migration, see the [API guide](docs/API.md).

## Licence and credits

The robot library derives from NiboRoboLib 3.6 by Nils Springob and nicai-systems. See [LICENSE](LICENSE) and [third-party notices](THIRD_PARTY_NOTICES.md) for the separate terms covering the Arduino core and board variant.

