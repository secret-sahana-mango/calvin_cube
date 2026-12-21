# Calvin Cube: Accessible Multisensory Interface

Embedded C++ firmware and hardware documentation for an assistive sensory game device co-designed for Calvin, a kindergartener with cortical visual impairment (CVI) and motor control challenges. Built during the UT Austin High School Research Academy (HSRA) in the Hello Maker Lab, expanding on earlier undergraduate prototypes.

## Project Overview

The Calvin Cube pairs a foot-controlled analog joystick with a 64x32 RGB LED matrix to create high-contrast, interactive games aimed at encouraging visual tracking and motor coordination. 

### Game Modes
The firmware includes three distinct game modes developed and tested in the Arduino IDE:
* **Level 1: Corner Finder**
* **Level 2: Direction Matcher**
* **Level 3: Target Hunting** *(Primary active mode)* — The user guides a 4x4 blue square across the 64x32 display using the joystick to hit randomly spawned 8x8 yellow targets. 

## Hardware & Wiring Architecture

* **Microcontroller:** Adafruit ESP32 Feather V2
* **Display:** 64x32 HUB75 RGB LED Matrix (1/16 scan rate)
* **Input:** QYF-860 2-Axis Analog Joystick (12-bit ADC resolution)
* **Audio (In Progress):** MAX98357A I2S Amplifier + Speaker (`audio_raw[]` PCM waveform array included in firmware for auditory feedback)
* **Enclosure:** Custom laser-cut housing generated via `TabbedBoxMaker` (`275.7 x 147.7 x 100 mm`) and 3D-printed joystick mounts.

### Confirmed ESP32 Feather V2 → HUB75 Pinout
Because the Feather V2 reassigns several default GPIO pins (and pins 34, 36, and 39 are input-only), the matrix mapping was custom-configured as follows:

| HUB75 Signal | Feather V2 Pin | GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **R1 / G1 / B1** | A5 / A0 / A1 | 4 / 26 / 25 | Upper half RGB data |
| **R2 / G2 / B2** | D27 / D33 / D14 | 27 / 33 / 14 | Lower half RGB data |
| **A / B / C / D** | D15 / D32 / SDA / SCL | 15 / 32 / SDA / SCL | Row address lines (`E_PIN = -1` for 1/16 scan) |
| **LAT / OE / CLK** | MOSI / SCK / MISO | MOSI / SCK / MISO | Control signals (clock lowered to `10 MHz` for stability) |
| **JOY_X / JOY_Y** | A2 / A3 | 34 / 39 | Input-only ADC1 pins for analog joystick |

## Engineering & Debugging Notes

* **Library Migration (`PxMatrix` → `ESP32-HUB75-MatrixPanel-DMA`):** Initially tested `PxMatrix`, which threw SPI register compilation errors (`miso_dlen`/`mosi_dlen`) on newer ESP32 board cores and lacked flexible RGB pin definitions. Switched to `ESP32-HUB75-MatrixPanel-DMA` (with `Adafruit_GFX`) to support custom pin mapping and DMA driving.
* **Color Channel & Ribbon Diagnostics:** Early hardware tests showed inverted Red/Green outputs and a dead Blue channel. Systematic backward continuity testing isolated a misaligned ribbon-to-breadboard pin order, which was resolved after rewiring and transferring components to a protoboard.
* **Joystick Deadzone & Calibration:** Serial Monitor testing revealed resting analog values drifting near `~2900` (on a 0–4095 scale) rather than exact center, causing the player sprite to drift toward the bottom-right. Implemented threshold deadzones (`< 1500` and `> 3500`) to eliminate drift.

## Dependencies & Setup

1. Install the **Arduino IDE** with the **ESP32 board package** (selecting *Adafruit ESP32 Feather V2*).
2. Install the required libraries via the Arduino Library Manager:
   * `ESP32-HUB75-MatrixPanel-DMA`
   * `Adafruit GFX Library` (and `Adafruit BusIO`)
3. Flash the desired game sketch to the Feather V2 via USB. *(Note: Each level currently runs as a separate sketch while a hardware mode-switch button is being integrated.)*

## Future Work
* Add a physical tactile switch on an analog input pin to toggle between Levels 1, 2, and 3 without reflashing.
* Finalize I2S speaker output (and optional haptic vibration motors) for multisensory feedback on target hits.
* Move from cardboard prototyping to a laser-cut plywood enclosure with an acrylic protective screen cover for classroom durability.
