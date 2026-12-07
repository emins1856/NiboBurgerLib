# API and migration

Include `NiboBurgerLib.h` and call the relevant initialization functions from `setup()` with interrupts enabled. All the functions below are in the `NiboBurger` namespace. The earlier modern header `NiboRoboLibBurger.h` remains usable.

| Module | Calls and behavior |
| --- | --- |
| LEDs | `beginLeds()` then `setLed(id, on)`, `toggleLed(id)` or `setLeds(first, second, third, fourth)`. IDs are 1 to 4. |
| Buttons | `beginAnalog()` then `buttons()` with masks `ButtonA`, `ButtonB`, `ButtonC` and `ButtonsUnstable`. `readButtonEvent()` returns an upper-case letter for a press, lower-case for a release and zero when empty. The small inherited buffer returns the newest event first. |
| Battery | `batteryMillivolts()` estimates supply in 20 mV steps. Zero means invalid. `batteryBelow(limit)` returns false for invalid readings and does not stop the robot. |
| Motors | `beginDrive()`, `setMotorPwm(left, right)`, `stopMotors()`. Signed commands saturate at ±1022 and quantize toward zero in steps of two. Explicitly stop at the end of movement. PWM controls duty and actual speed depends on load and battery. |
| Odometry | `readTicks(left, right, reset)` captures paired signed 16-bit tick counts and optionally clears both. Counts wrap. Tick sign follows commanded direction and distance conversion depends on gearing and calibration. |
| ADC and IR | `beginAnalog()`, `analogUpdated()`, `readAnalog(channel, mode)`. Use the `ANALOG_*` channel constants. Raw samples are 10-bit and negative differential readings clamp to zero. Poll `analogUpdated()` from one foreground consumer. |
| Surface and colour | `beginSurface()` starts the scanner and loads stored calibration or defaults. `readSurface(SURFACE_C)` and other `SURFACE_*` readings use calibration units. `surfaceRgb()` and `surfaceHsv()` return packed values in component order from most to least significant byte. |

## Shared hardware

The ADC scanner and Arduino `analogRead()` use the same peripheral. Avoid `analogRead()` while scanning. Leave sensor enable pins and motor PWM pins to the drivers. Drive reserves Timer1 and INT0/INT1 for motor PWM and odometry, and the board core ignores Arduino interrupt registration for those two inputs when drive owns them. INT2 can serve rising or falling edges on PB2 when that pin is available. LED 2 shares PB2. Timer0 supplies Arduino timing. Avoid libraries that reconfigure timers, ADC or robot pins without checking the variant and drivers.

## Upgrading an original NiboRoboLib sketch

Try the original sketch with `NIBOburger.h` and the new board first. Legacy `Engine` speed and target commands and explicit EEPROM calibration remain available. Legacy `Sensor.activate()` remains a stub. Pass a `SURFACE_*` constant to `SurfaceSensor.get()`. For new sketches, initialize the needed modules individually. Full legacy initialization starts drive and surface sensing and includes a startup delay.

