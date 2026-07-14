# Traffic Signal Simulation (Arduino)

A simple traffic light controller built with Arduino, simulating a standard Red → Green → Yellow → Off cycle, with a pedestrian/pushbutton override to cut the green phase short.

## Overview

This project uses a finite state machine (FSM) to control three LEDs (Red, Green, Yellow) representing a traffic signal, along with a pushbutton that can interrupt the green light early (e.g., to simulate a pedestrian crossing request).

## Circuit / Hardware

| Component        | Arduino Pin | Mode           |
|-------------------|-------------|----------------|
| Red LED           | 6           | OUTPUT         |
| Green LED         | 7           | OUTPUT         |
| Yellow LED        | 8           | OUTPUT         |
| Pushbutton        | 13          | INPUT_PULLUP   |

**Wiring notes:**
- Each LED should be wired through a current-limiting resistor (e.g., 220Ω) to GND.
- The pushbutton is wired using `INPUT_PULLUP`, so it should connect the pin to **GND** when pressed (no external resistor needed). The pin reads `LOW` when pressed.

## States

The signal cycles through four states:

1. **RED** — Red LED on. Stays for **4000 ms**, then transitions to GREEN.
2. **GREEN** — Green LED on. Transitions to YELLOW either:
   - After **3000 ms**, or
   - Immediately if the pushbutton is pressed (early interrupt).
3. **YELLOW** — Yellow LED on. Stays for **1000 ms**, then transitions to OFF.
4. **OFF** — All LEDs off. Stays for **200 ms** (a brief all-off gap), then transitions back to RED.

State timing is tracked using `millis()` (non-blocking), so the loop keeps running without using `delay()`.

## State Diagram

```
RED (4s) → GREEN (3s, or button press) → YELLOW (1s) → OFF (0.2s) → RED → ...
```

## How It Works

- `currState` holds the current state (`RED`, `GREEN`, `YELLOW`, `OFF`) using an `enum`.
- `lastChangeTime` stores the timestamp (from `millis()`) of the last state change.
- On every loop iteration, `elapsed` is calculated as the time since the last state change.
- A `switch` statement checks the current state and decides whether to transition, based on elapsed time (and, for GREEN, the button state as well).

## Getting Started

1. Wire up the LEDs and pushbutton as described above.
2. Open the `.ino` sketch in the Arduino IDE.
3. Select your board and port under **Tools**.
4. Upload the sketch.
5. Watch the LEDs cycle through Red → Green → Yellow → Off, or press the button during the Green phase to skip ahead to Yellow.

## Possible Improvements

- Add a second traffic light (perpendicular direction) so both intersections are in sync.
- Debounce the pushbutton to avoid false triggers from electrical noise.
- Replace magic numbers (4000, 3000, 1000, 200) with named constants for readability.
- Add a pedestrian "walk/don't walk" LED tied to the button press.

## License

Feel free to use, modify, and share this project.
