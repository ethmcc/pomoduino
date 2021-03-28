# Wiring Pomoduino

[Wiring overview](wiring.svg) · [Numbered LCD pinout](lcd-pinout.svg) · [Electrical schematic](schematic.svg) · [Schematic PDF](schematic.pdf) · [Editable KiCad project](schematic/pomoduino.kicad_pro)

To edit the schematic, open `pomoduino.kicad_pro` and keep the files in [its folder](schematic/) together.

## Select the LCD and buzzer

Use a 16×2 HD44780-compatible parallel module with a 16-pin header. Check the labels on your board against the pin map. For this direct wiring, choose a module whose documentation specifies a 5 V backlight input with onboard current limiting. Use an active 5 V piezo buzzer whose rated current fits your Uno’s GPIO specification. Check the buzzer’s rated current and polarity before connecting it. Arduino lists 20 mA per I/O pin for the Uno R3. For an Uno-compatible board, check its own limit. [Arduino Uno R3 pinout](https://docs.arduino.cc/resources/pinouts/A000066-full-pinout.pdf)

## Connect the breadboard

1. With the Uno unplugged, connect its **5V** and **GND** pins to the breadboard’s power and ground rails. If the board uses split rails, check continuity across the sections you intend to use.
2. Connect **VSS**, **R/W** and **K** to GND. Connect **VDD** and **A** to 5V for the specified LCD.
3. Put the potentiometer’s outer terminals on 5V and GND and connect the wiper to **VO**.
4. Connect **RS** and **E** to D7 and D8. Connect **DB4–DB7** to D9–D12 in order. Leave **DB0–DB3** open.
5. Connect the two normally open switch contacts to **D2** and **GND**. On a four-leg tactile switch, use one lead from each contact pair. The sketch enables the Uno’s internal pull-up.
6. Connect the compatible active buzzer’s positive terminal to **D3** and its return to **GND**. Check jumper destinations against the table before applying power.

## LCD pin table

| LCD pin | Label | Connect to |
| --- | --- | --- |
| 1 | VSS | GND |
| 2 | VDD | 5V |
| 3 | VO | 10 kΩ potentiometer wiper |
| 4 | RS | Uno D7 |
| 5 | R/W | GND |
| 6 | E | Uno D8 |
| 7–10 | DB0–DB3 | Open |
| 11 | DB4 | Uno D9 |
| 12 | DB5 | Uno D10 |
| 13 | DB6 | Uno D11 |
| 14 | DB7 | Uno D12 |
| 15 | A | 5V |
| 16 | K | GND |

The pin numbering follows ELEGOO’s example. Read the markings on your module to locate pin 1. [ELEGOO LCD1602 schematic](https://wiki.elegoo.com/en/oshw-getting-started-%26-kits/lcd1602#connection-schematic)

## Power

Use USB for upload and initial checks. I used a nominal 9 V battery with a snap-to-barrel lead on my breadboard build. For portable power, verify the board’s input specification and confirm the plug polarity against it. ELEGOO documents a 7–12 V input and a 2.1 mm center-positive barrel plug for its Uno R3. Use the board’s barrel input for the battery. [ELEGOO specifications](https://uk.elegoo.com/products/elegoo-uno-r3-board) · [ELEGOO board guide](https://epow0.org/~amki/car_kit/Datasheet/ELEGOO%20UNO%20R3%20Board.pdf#page=2)

## First power-up

| What you see | What to check |
| --- | --- |
| LCD backlight is off | Check 5V and GND, backlight polarity and the module’s backlight requirements. |
| Backlight is on but text is missing | Turn the contrast potentiometer. Check VO, display power, and the common ground. |
| Dark blocks or garbled text | Check R/W is grounded, and trace RS, E and DB4–DB7 against the pin table. |
| The timer ignores a press | Check that the switch closes between D2 and GND. Verify which legs share a contact on a four-leg switch. |
| Break message appears without sound | Check active buzzer type, polarity, D3 wiring, and ratings. |

See the [breadboard test](../docs/verification.md#breadboard-test) for the expected display states and chimes.
