# Programming and troubleshooting

The board profile targets a standard ATmega16A NIBO Burger with its factory 15 MHz clock configuration. In command-line tools the board ID is `nibo:avr:niboburger`. The ATmega1284P upgrade and other NIBO robots require different profiles.

## USBasp

1. Verify Blink before connecting the robot. Save any existing firmware and calibration you want to keep before replacing firmware. ISP flash upload performs a chip erase, and EEPROM preservation depends on the existing EESAVE fuse.
2. Power the robot, connect the integrated USB programmer and select **Tools > Programmer > USBasp**. The host needs USBasp access. Windows requires a compatible USBasp driver, and Linux may require a USB access rule. See the [USBasp project](https://www.fischl.de/usbasp/).
3. Choose **Sketch > Upload Using Programmer**. This uses USB directly and requires no serial port. The board supplies a flash programming recipe. Leave **Burn Bootloader** unused.

Keep the wheels clear before connecting or powering the robot with a motor sketch installed.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| Board missing | Confirm the active sketchbook, the exact hardware path and that the IDE was restarted. |
| Compiler or AVRDUDE missing | Install Arduino AVR Boards 1.8.6 in Boards Manager. |
| Library missing or duplicated | Check the selected library in verbose compilation output. Move an old NIBOburger copy out of the active sketchbook when migrating. |
| USBasp inaccessible | Check robot power, the USB data cable and OS driver or permissions. |
| Serial Monitor is empty | Serial examples use the ATmega16A UART at 9600 baud. The integrated USBasp provides ISP. Use a suitable logic-level UART adapter and check the wiring for your robot revision. |

## Command-line verification

With Arduino CLI configured for your sketchbook and the components installed, run:

```sh
arduino-cli core install arduino:avr@1.8.6
arduino-cli board details --fqbn nibo:avr:niboburger
arduino-cli compile --fqbn nibo:avr:niboburger examples/Blink
```

Run the last command from the source checkout. On Windows, [Verify-Examples.ps1](../tools/Verify-Examples.ps1) compiles every example without contacting the robot.

