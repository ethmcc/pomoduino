# Pomoduino

I built a one-button Arduino focus timer with an 80-column LCD countdown and a tomato icon for each completed work interval. This guide shows how to wire it and run the sketch.

[![Pomoduino running on a breadboard. The blue LCD shows two completed intervals and the remaining time as a bar.](docs/photo2.jpg)](docs/photo2.jpg)

## 1. Gather the parts

| Qty | Part |
| --- | --- |
| 1 | Arduino Uno R3 or ELEGOO Uno R3 |
| 1 | 16×2 HD44780-compatible **parallel** LCD with a 5 V backlight and built-in current limiting for the direct hookup shown |
| 1 | 10 kΩ potentiometer |
| 1 | Normally open momentary push button |
| 1 | Polarized 5 V active piezo buzzer rated for direct drive from the board’s GPIO |
| 1 | Solderless breadboard |
| Assorted | Jumper wires |
| 1 | USB data cable for upload and initial power |

I powered my breadboard build from a 9 V battery through a snap-to-barrel lead. USB is the simplest power source for initial setup. See the [hardware guide](hardware/README.md#power) for barrel power and component checks.

## 2. Wire the circuit

[![Wiring overview with the Uno, push button, buzzer, contrast potentiometer, and parallel LCD.](hardware/wiring.svg)](hardware/wiring.svg)

With power disconnected, wire the LCD using the [numbered header diagram](hardware/lcd-pinout.svg). The six LCD signals use Uno D7–D12. Put the 10 kΩ potentiometer across 5V and GND and connect its wiper to LCD VO. Connect the button across **D2 and GND**, and the compatible active buzzer across **D3 (+) and GND (−)**. All parts share Uno GND.

[Step-by-step wiring and pin table](hardware/README.md) · [Electrical schematic](hardware/schematic.svg) · [Schematic PDF](hardware/schematic.pdf) · [Editable KiCad project](hardware/schematic/pomoduino.kicad_pro)

## 3. Upload and start

In Arduino IDE, install **Arduino AVR Boards** and **LiquidCrystal**. Open [Pomodoro.ino](Pomodoro/Pomodoro.ino), select **Arduino Uno** and your board’s USB port, then upload. The tested versions are Arduino AVR Boards **1.8.6** and LiquidCrystal **1.0.7**.

<details>
<summary>Build and upload with Arduino CLI</summary>

Run these commands from the repository root. Replace `YOUR_PORT` with the port reported for your board.

```sh
arduino-cli core update-index
arduino-cli core install "arduino:avr@1.8.6"
arduino-cli lib install "LiquidCrystal@1.0.7"
arduino-cli compile --fqbn arduino:avr:uno --warnings all Pomodoro
arduino-cli board list
arduino-cli upload --fqbn arduino:avr:uno --port YOUR_PORT Pomodoro
```

</details>

Turn the contrast knob until the display reads **Push to start**. Press the button to start a five-minute interval. Edit `pomodoro_minutes` in the sketch for a different whole-minute interval, such as 25, then upload again.

| Display | What to do |
| --- | --- |
| **Push to start** | Press once to begin a work interval. |
| **Countdown bar** | Let it run. A press restarts the interval without adding a tomato. |
| **Short break!** | The timer adds a tomato and sends three buzzer pulses. Press when ready to resume. |
| **Long break!** | The fourth tomato triggers five pulses. Press once to clear the set, pause briefly, then press again to start. |

Breaks are untimed. Progress clears when the board loses power. If the display or button behaves unexpectedly, see [first-power-up checks](hardware/README.md#first-power-up).

## How the display works

![Two five-column glyphs form a tomato. Six progress glyphs fill zero through five columns.](docs/lcd-glyphs.svg)

The HD44780 has eight custom character slots. Pomoduino uses two for the tomato halves and six for the countdown, filling the lower row with full cells and a partial cell. Sixteen cells × five columns gives the bar 80 possible columns. The timer checks expiry independently of LCD refresh and uses a falling-edge interrupt to register the button press. [Firmware design](docs/design.md)

## Try it in simulation

The [Wokwi project](simulation/wokwi/README.md) lets you try the button, watch the countdown, and capture the D3 buzzer pulses before wiring a board.

## My breadboard build

| Idle | Work | Long break |
| --- | --- | --- |
| [![LCD reads Push to start.](docs/photo1.jpg)](docs/photo1.jpg) | [![LCD shows two tomato icons and a partial countdown bar.](docs/photo2.jpg)](docs/photo2.jpg) | [![LCD shows four tomato icons and reads Long break!](docs/photo3.jpg)](docs/photo3.jpg) |
| Waiting for the first press | Countdown with two intervals completed | A full set of four intervals |

I took these photos while testing the timer on my ELEGOO Uno R3 in 2021. See the [build and test notes](docs/verification.md) for what to expect when you run it.

## Credits and licenses

Ethan McCarthy created Pomoduino, its documentation and diagrams, and the project photos.

- The firmware and supporting code are available under the [MIT License](LICENSE).
- The project documentation, diagrams, and photos are available under [CC BY 4.0](LICENSES/CC-BY-4.0.txt).

Suggested credit for sharing the documentation, diagrams, or photos:

> [Pomoduino](https://github.com/ethmcc/pomoduino) by Ethan McCarthy, licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

Indicate any changes you make to the shared material. Third-party dependencies retain their own licenses.
