# Simon Says – Arduino Memory Game
**Course:** COMP 120 – Project 2  
**Group Members:** Dexter, [First Name 2], [First Name 3]  

An interactive electronic memory game built on an **Arduino Uno** using two LEDs, two pushbuttons, and a piezo buzzer. The Arduino generates an expanding random sequence of Left and Right audio-visual cues that the player must memorize and repeat within a 3-second time limit per input.

---

## Table of Contents
- [Game Overview](#game-overview)
- [Hardware & Wiring](#hardware--wiring)
- [Circuit Diagrams](#circuit-diagrams)
- [How to Run & Play](#how-to-run--play)
- [Software Design & Code Structure](#software-design--code-structure)
- [Serial Monitor Output](#serial-monitor-output)

---

## Game Overview
1. **Startup:** When powered on, the piezo buzzer plays a short introductory melody to signal the start of the game.
2. **Sequence Display:** The game begins at Level 1 with a single random light (`Left` or `Right`) illuminated for **250 ms** alongside its distinct audio tone.
3. **Player Input:** The player repeats the sequence by pressing the corresponding Left and Right pushbuttons in the exact same order.
4. **3-Second Timer:** Each button press must occur within **3 seconds** of the previous step.
5. **Progression & Reset:**
   - **Pass:** A confirmation chime plays, and the game advances to the next level with one additional random step appended to the sequence.
   - **Fail (Wrong Button or Timeout):** An error buzz and game-over melody play, and the game automatically resets back to Level 1.

---

## Hardware & Wiring

### Components Required
- 1 × Arduino Uno
- 2 × LEDs (Left and Right)
- 2 × Pushbuttons (Left and Right)
- 1 × Piezo Buzzer
- 3 × Resistors (current-limiting for LEDs and buzzer)
- 1 × Breadboard & Jumper Wires

### Pinout Reference
| Component | Arduino Pin | Wiring Notes |
| :--- | :---: | :--- |
| **Pushbutton 1 (Left)** | `13` | Wired to GND (uses internal `INPUT_PULLUP`) |
| **LED 1 (Left)** | `12` | Anode to Pin 12; cathode connected via resistor to GND |
| **Piezo Buzzer** | `11` | Positive lead via resistor to Pin 11; negative lead to GND |
| **LED 2 (Right)** | `10` | Anode to Pin 10; cathode connected via resistor to GND |
| **Pushbutton 2 (Right)** | `9` | Wired to GND (uses internal `INPUT_PULLUP`) |

---

## Circuit Diagrams

### Tinkercad Simulation & Schematic
<img width="547" height="528" alt="Tinkercad Circuit Diagram" src="https://github.com/user-attachments/assets/034913bb-5e7d-4fa2-b5dd-f9dcb9edfdcd" />

### Physical Hardware Setup
<img width="400" height="600" alt="Hardware Breadboard Circuit" src="https://github.com/user-attachments/assets/38aaa6fc-ce88-4508-9dff-500166114825" />

---

## How to Run & Play

### Running the Code
1. Clone or download this repository (`comp120_project2`).
2. Wire the breadboard components to the Arduino Uno according to the [Pinout Reference](#pinout-reference) table above.
3. Open the `.ino` sketch file in the **Arduino IDE**.
4. Select **Arduino Uno** under *Tools > Board* and choose the active COM/USB port under *Tools > Port*.
5. Click **Upload** (`Ctrl + U` / `Cmd + U`).
6. *(Optional)* Open the **Serial Monitor** (`Ctrl + Shift + M` / `Cmd + Shift + M`) and set the baud rate to **`9600`** to view live level logs and button feedback.

### Playing the Game
1. Listen for the startup tune.
2. Watch the Left (Pin 12) and Right (Pin 10) LEDs flash a pattern.
3. Press the Left (Pin 13) and Right (Pin 9) buttons in the matching order—making sure not to pause for more than 3 seconds between presses.
4. Keep matching the growing sequence to see how high a level you can reach!

**Example Gameplay:**
- **Arduino displays:** `L → L → R → L → R`
- **Player presses:** `Left → Left → Right → Left → Right` *(Success chime → Advances to Level 6)*
- **Player presses:** `Left → Right...` *(Error buzz + Game Over tune → Resets to Level 1)*

---

## Software Design & Code Structure

This project applies modular embedded software engineering practices by avoiding unnecessary global variables, encapsulating behavior into single-purpose functions, using constants for hardware pins and timings, and retaining round state via `static` local variables and arrays.

### Key Programming Concepts Used
- **Arrays:** Stores the growing sequence of Left/Right steps across rounds.
- **Static Local Variables:** Preserves the sequence array and current level index across `loop()` iterations without exposing global state.
- **Constants (`const`):** Centralizes pin assignments, buzzer frequencies, 250 ms flash duration, debounce thresholds, and the 3000 ms timeout limit.
- **Non-Blocking Timing (`millis()`):** Accurately enforces the 3-second response window per button press.
- **Input Debouncing:** Waits for clean button release states to prevent accidental double inputs.

### Function Breakdown
| Function | Responsibility |
| :--- | :--- |
| `setup()` | Configures LED, button (`INPUT_PULLUP`), and buzzer pins; initializes Serial communication at `9600` baud; plays the intro tune. |
| `loop()` | Manages game state transitions, appends a new random step each round, tracks the current level, and triggers game resets on failure. |
| `showSequence()` | Iterates through the stored sequence array and flashes the corresponding LEDs (250 ms) with matching audio tones. |
| `checkPlayerInput()` | Compares each player button press sequentially against the expected element in the sequence array. |
| `waitForButton()` | Polls both pushbuttons and enforces the 3-second (`3000 ms`) timeout using `millis()`. |
| `waitForRelease()` | Blocks until the active pushbutton is released to debounce the input. |
| `playIntroTune()` | Plays the startup melody when the game begins or resets. |
| `playErrorSound()` | Plays a low buzz when the player presses the wrong button or runs out of time. |
| `playEndTune()` | Plays the game-over melody before restarting at Level 1. |

---

## Serial Monitor Output

While the physical LEDs and piezo buzzer provide the primary user interface, the Serial Monitor outputs real-time diagnostics at **`9600` baud**:

```text
Game starting...
Level 1:
LED sequence: L
You pressed: L
Correct! Move to next level!
Level 2:
LED sequence: LR
You pressed: LR
Correct! Move to next level!
Level 3:
LED sequence: LRL
You pressed: LRL
Correct! Move to next level!
Level 4:
LED sequence: LRLR
You pressed: LRLL
Incorrect button!
Wrong or timeout! Game Over!
