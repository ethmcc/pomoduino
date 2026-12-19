# Firmware design

## Display

![Bitmaps showing the two tomato halves and six levels of progress fill.](lcd-glyphs.svg)

The eight-letter heading leaves room for four two-cell tomatoes. The bottom row uses a full glyph for each group of five columns, a partial glyph for the remainder, and spaces for unused cells. Each refresh writes exactly sixteen cells. The sketch initializes the two-row LCD before uploading the [custom characters](../Pomodoro/Pomodoro.h).

## Controls and alerts

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Work: Press
    Work --> Work: Press to restart
    Work --> ShortBreak: Completion 1–3
    Work --> LongBreak: Completion 4
    ShortBreak --> Work: Press
    LongBreak --> Idle: Press to clear set
```

D2 uses the Uno’s internal pull-up. A falling-edge interrupt sets a pending flag for the main loop, which handles the state change. The program drives D3 high for 64 ms and low for 64 ms per pulse. Short breaks request three pulses and the long break requests five.

The pulse delays block the loop. The main loop handles a pending press after the alert finishes. Multiple edges can collapse into a single press, and the long-break reset ignores presses during its 1.2-second settling delay. Pause briefly after clearing the set before starting again.

## Countdown

The guide sketch uses five minutes by default. At each iteration it checks whether the elapsed time has reached the interval length. It refreshes the display separately at half a column’s worth of time. The unsigned `millis()` difference remains valid across one counter wrap for intervals shorter than the counter period.

For whole-minute intervals, each minute is exactly 750 ms per LCD column. Rounding the remaining columns up keeps the first column visible for its full time slice and starts the bar at 80 columns. For the five-minute setting, a column represents 3,750 ms and display refresh runs every 1,875 ms while work is active.
