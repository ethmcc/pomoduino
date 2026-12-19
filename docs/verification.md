# Build and test notes

## Breadboard test

I built and tested Pomoduino on an ELEGOO Uno R3 with a parallel LCD1602, a 10 kΩ contrast pot, a push button, and an active buzzer. I powered it from a 9 V battery through the barrel jack. These are the checks I made by pressing the button, watching the LCD, and listening to the buzzer. [Wiring guide](../hardware/README.md) · [Photos](../README.md#my-breadboard-build)

| Try this | What I observed |
| --- | --- |
| Power up and press the button | “Push to start” appeared at boot. Pressing the button started the countdown. |
| Press again during work | The countdown bar refilled and the tomato count stayed the same. |
| Finish one of the first three intervals | A tomato appeared, the LCD showed “Short break!”, and I heard the shorter chime. Pressing the button started the next interval. |
| Finish the fourth interval | The LCD showed four tomatoes and “Long break!”, and I heard the longer chime. One press cleared the set. After a brief pause, the next press started work, and tomatoes accumulated again. |

## Compile and simulate

I compiled the sketch for Arduino Uno using Arduino CLI 1.3.1, Arduino AVR Boards 1.8.6, and LiquidCrystal 1.0.7. The build passed with four unused-parameter warnings from the AVR core. The hosted GitHub Actions Uno build also passed. [Build instructions](../README.md#3-upload-and-start)

I ran the compiled firmware through the repository’s AVR8js check for a complete four-interval set. Each interval took five simulated minutes. The countdown started with all 80 LCD columns filled, and the LCD states, restart, and next-set checks passed. D3 produced three pulses per short break and five at the long break, with pulse widths and gaps of about 64 ms. [Run the simulation](../simulation/wokwi/README.md)

## Schematic check

KiCad 9.0.0 reported **0 errors and 0 warnings**. I ran the electrical rules check on the [KiCad project](../hardware/schematic/pomoduino.kicad_pro) with its included symbol library.
