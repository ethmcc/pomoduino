# Simulate Pomoduino in Wokwi

This project uses Wokwi’s generic Uno and parallel LCD1602 models. It follows the [build wiring](../../hardware/README.md), including backlight A to 5V and K to GND. The analyzer records **D3** on channel 0 and **D2** on channel 1.

## Run the build-guide sketch

Install the versions in the [main guide](../../README.md#3-upload-and-start). Compile from the repository root into the path configured in [wokwi.toml](wokwi.toml).

```sh
arduino-cli compile --fqbn arduino:avr:uno --warnings all \
  --output-dir build/wokwi Pomodoro
```

Open `simulation/wokwi` as the project folder in VS Code with the licensed Wokwi extension and run **Wokwi: Start Simulator**. The LCD should show “Push to start.” Press the blue button to begin a five-minute interval. Stop the simulator to write the analyzer recording to `build/wokwi/pomoduino.vcd`. For the browser editor, use [diagram.json](diagram.json), the two files from [Pomodoro](../../Pomodoro), and LiquidCrystal 1.0.7.

## Repeat the state and pulse checks

```sh
npm ci --prefix simulation/wokwi
node simulation/wokwi/check-firmware.cjs build/wokwi/Pomodoro.ino.hex 16
```

The check runs all four five-minute intervals, restarts one countdown, and checks the reset into a new set. The last argument is the expected number of full LCD cells when work starts. [Test results](../../docs/verification.md#compile-and-simulate)

Use the [wiring guide](../../hardware/README.md#select-the-lcd-and-buzzer) to check component ratings before connecting the LCD and buzzer to a board.

[Wokwi LCD model](https://docs.wokwi.com/parts/wokwi-lcd1602) · [Wokwi logic analyzer](https://docs.wokwi.com/parts/wokwi-logic-analyzer) · [Wokwi VS Code configuration](https://docs.wokwi.com/vscode/project-config)
