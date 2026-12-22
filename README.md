# Calvin Cube

A foot-controlled LED game console built for a young learner with Cortical Visual Impairment (CVI). We developed this through UT Austin's High School Research Academy (HSRA) and Hello Maker Studio in collaboration with Rosedale School.

[Drag and drop photos/final_vid.mp4 here in the GitHub editor]

### Research Poster
<a href="./poster.png">
  <img src="./poster.png" width="700" alt="UT Austin HSRA Research Poster"/>
</a>

---

## Why We Built This
Our co-designer, Calvin*, is a pre-kindergarten student at Rosedale School with Cortical Visual Impairment (CVI) and limited fine-motor control. Because kids with CVI often deal with visual crowding on standard screens, we researched accessible interfaces and designed a game layout using large, high-contrast geometric shapes on a dark 64x32 RGB LED matrix paired with simple audio cues.

When we started testing our early prototypes, we realized a standard hand-held joystick column was too hard for Calvin to grip and control consistently. Because he has strong left-foot mobility, we redesigned the controller into a flat, custom-measured 3D-printed foot pedal so he could play on his own.

---

## What Went Wrong & How We Debugged It
Getting the 64x32 LED matrix to talk to the Adafruit ESP32 Feather V2 took way more low-level debugging than we expected. We started with the `PxMatrix` library, which immediately threw ESP32 SPI struct errors (`miso_dlen` vs. `ms_dlen`) and hard-coded pin conflicts. After checking the half-scan (1/16) RAM requirements, we switched over to `ESP32-HUB75-MatrixPanel-DMA`, remapped input-only pins (GPIO 34, 36, and 39) to safe outputs, and lowered the I2S clock to 10 MHz (`HZ_10M`) with `clkphase` alignment so the 3.3V signals wouldn't decay.

Even after the code compiled, our early breadboard tests swapped red and green channels and dropped blue completely. Instead of guessing, we logged every color output in a spreadsheet and used a multimeter to run reverse continuity checks across every ribbon and jumper segment until we caught a reversed ribbon pinout. Once the breadboard setup was stable, we soldered the ESP32, MAX98357A speaker amp, and joystick onto a color-coded protoboard so wires wouldn't wiggle loose.

For the controls, reading raw 12-bit analog values (`0-4095`) from the QYF-860 joystick in the serial monitor showed that the resting baseline drifted around ~2900 instead of sitting cleanly at the midpoint. We set directional deadzone thresholds (`<1500` and `>3500`) in the main loop so coarse foot movements would map cleanly to 2D cursor movement. On the physical side, we went through multiple Onshape iterations to get the foot pedal dimensions right and used the `TabbedBoxMaker` CLI tool to generate interlocking laser-cut panels for the enclosure.

---

## Repository Contents

| Folder | What's Inside | Preview |
| :--- | :--- | :---: |
| [firmware/](./firmware) | Arduino C++ code for the ESP32 Feather V2, including the main game loop for three progressive modes and joystick calibration tests. | <img src="photos/03_matrix_working.png" width="160"/> |
| [hardware/](./hardware) | Pinout mapping spreadsheet and full wiring schematic for the ESP32, HUB75 LED matrix, QYF-860 joystick, and MAX98357A speaker amp. | <img src="hardware/wiring_diagram.png" width="160"/> |
| [cad/](./cad) | Onshape 3D-printed parts, documenting our iterations from a hand joystick to the custom foot pedal and internal ESP32 mounting bracket. | <img src="photos/01_ribbon_wiring.png" width="160"/> |
| [laser_cut/](./laser_cut) | xTool Creative Space (.xcs) files and CLI commands used to generate the interlocking cardboard enclosure with TabbedBoxMaker. | <img src="photos/05_enclosure_interior.png" width="160"/> |
| [photos/](./photos) | Build progression photos and demo videos from breadboard debugging to the finished prototype. | <img src="photos/06_all_components_inside.png" width="160"/> |

---

## Game Modes
1. **Corner Finder:** Spawns a large stationary red square (14x14) in one of the four corners. Pushing the foot pedal diagonally toward that corner flashes the screen green.
2. **Direction Matcher:** Moves a red square (12x12) slowly in one direction (up, down, left, or right). Pushing the pedal in the matching direction flashes green and spawns a new round.
3. **Target Hunting:** A 2D steering game where the player guides a small blue square (4x4) around the screen to hit randomly spawned yellow targets (8x8) with non-overlapping spawn checks.

---

## Bill of Materials

| Part | Role | Approx. Cost |
| :--- | :--- | :---: |
| Adafruit ESP32 Feather V2 | Main microcontroller (12-bit ADC, I2S DMA) | ~$20 |
| 64x32 RGB LED Matrix (HUB75, P4) | High-brightness, 1/16 scan display | ~$25 |
| QYF-860 Analog Joystick | 2-axis directional input | ~$5 |
| Adafruit MAX98357A I2S Amp + Speaker | Audio feedback and reward cues | ~$10 |
| 5V 4A Power Supply & Protoboard/Wiring | Dedicated matrix power and soldered bus | ~$10 |
| PLA Filament & 4mm Cardboard | 3D-printed pedal/bracket and laser-cut box | ~$5 |
| **Total** | | **~$75** |

---

## Team & Roles
- **Sahana Ranganathan:** Researched CVI interface design and built the game layout, wrote the main C++ game loop, handled the HUB75 DMA library migration and 12-bit joystick calibration, designed the Onshape 3D CAD parts (foot pedal and ESP32 mount), generated the tabbed enclosure via CLI, and helped run spreadsheet/multimeter diagnostics.
- **Elaine Mathew:** Designed the hardware stack architecture, mapped the ESP32-to-HUB75 and MAX98357A pinouts, handled breadboard-to-protoboard soldering and wiring integration, and ran multimeter continuity debugging.

Mentored by **Professor Patrick Benfield** at UT Austin's Hello Maker Studio (College of Natural Sciences, High School Research Academy).

## Acknowledgments
Thanks to Professor Patrick Benfield and the Hello Maker Studio staff for lab access and guidance, the UT Austin undergraduate team whose initial research we built upon, Calvin and the staff at Rosedale School, and our morning HSRA cohort.

## What We'd Do Next
- Upgrade the enclosure from 0.16" cardboard to laser-cut plywood with a 3D-printed bezel and clear acrylic screen cover so it holds up in a classroom.
- Wire up a physical mode-switch button so teachers can change game levels without re-uploading code.
- Log reaction times and target-hit accuracy across sessions to see if we can quantitatively measure visual-motor progress over time.

## References
- Chang, M. Y., Merabet, L. B., Borchert, M., et al. (2024). *Special Commentary: Cerebral/Cortical Visual Impairment Working Definition.* Ophthalmology, 131(12), 1359–1365.
- Perkins School for the Blind. (2021). *Understanding CVI: What it is & why it’s an enormous crisis.*

## License
MIT License — see [LICENSE](./LICENSE).

_*Calvin is a pseudonym._
