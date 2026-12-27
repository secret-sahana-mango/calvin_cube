# Calvin Cube

A foot-operated multisensory feedback device built for a young learner with Cortical Visual Impairment (CVI). Following our crash course into assistive design in engineering principles, we developed this through UT Austin's High School Research Academy (HSRA) and Hello Maker Studio in collaboration with Rosedale School.

https://github.com/user-attachments/assets/195aeede-99c0-44bd-8621-6f49373b18be

^played using the hand-operated controller for easier video logistics.

### Research poster
_Presented at UT Austin's HSRA Symposium (July 2026)._
<a href="./poster.png">
  <img src="./poster.png" width="700" alt="UT Austin HSRA Research Poster"/>
</a>

---

## Project motivation

Sensory play is a foundational part of early childhood development, as it builds associative cognitive skills and cause-and-effect understanding in young learners. This allows them to practice interpreting and interacting with the world around them. Our co-designer, Calvin, is a pre-kindergarten student at Rosedale School with Cortical Visual Impairment (CVI) and limited fine-motor control. Because standard toys and screens rely on cluttered visuals and fine hand dexterity, kids with CVI and motor delays are often locked out of the self-directed sensory play that drives early visual-motor growth.

To bridge that gap, we built the Calvin Cube: an interactive sensory device tailored specifically to what we learned about Calvin's perception and motor abilities. Since people with CVI often experience visual crowding when facing complex imagery and often find it easier to concentrate on a specific, anchoring brighter light, we designed a high-contrast interface: large, bold geometric shapes against a dark 64x32 RGB LED matrix. We also made this multimodal, with immediate visual and audio feedback when he responded in the intended way. In addition, when early testing showed that a standard hand-held joystick was too difficult to grip and sustain play with, we considered his strengths (specifically his strong left-foot mobility) and designed a flat, custom-measured 3D-printed foot pedal so he could more successfully and independently control the interface.

---

## Engineering & debugging process
Getting the 64x32 LED matrix to communicate with the Adafruit ESP32 Feather V2 took way more low-level debugging than we initially anticipated. We started with the PxMatrix library, which immediately threw ESP32 SPI struct errors (specifically, incompatibility with miso_dlen vs. ms_dlen) and hard-coded pin conflicts (we were not able to customize our GPIO pins). After checking the RAM requirements, we switched over to our current ESP32-HUB75-MatrixPanel-DMA and reconfigured the input-only pins to safer outputs.

Even after the initial code compiled onto the matrix, our early breadboard tests inexplicably swapped red and green channels and lacked any blue outputs. To systematically find the source of the issue, we logged every color output in a spreadsheet and used a multimeter to run reverse continuity checks across every ribbon and jumper segment until we _finally_ caught a reversed ribbon pinout. Once the breadboard setup was more stable, we soldered the ESP32, MAX98357A speaker amp, and joystick onto a color-coded protoboard to prevent wires from coming loose during testing and operation.

As for the controls, a simple program reading raw 12-bit analog values from the QYF-860 joystick in the Serial Monitor indicated to us that the joystick's resting baseline was drifting around 2900 pixels instead of remaining at the midpoint by default. We worked around this by setting directional deadzone thresholds in the main loop so foot movements would more cleanly produce cursor movement and so that a lack of foot movement would produce a resting cursor.

On the physical side, we went through multiple Onshape iterations to get the foot pedal dimensions right for 3D-printing, and we used the TabbedBoxMaker CLI tool to generate interlocking laser-cut panels for the electronics enclosure.

---

## Repository contents

| Folder | Contents | Preview :D |
| :--- | :--- | :---: |
| [firmware/](./firmware) | Contains Arduino C++ code for the ESP32 Feather V2, including the main game loop for three progressive modes and joystick calibration tests. | <img src="photos/03_matrix_working.png" width="160"/> |
| [hardware/](./hardware) | Contains pinout-mapping spreadsheet and full wiring schematic for the ESP32, HUB75 LED matrix, QYF-860 joystick, and MAX98357A speaker amp. | <img src="hardware/wiring_diagram.png" width="160"/> |
| [cad/](./cad) | Contains Onshape 3D-printed parts, documented iterations from a hand joystick to the custom foot pedal and internal ESP32 mounting bracket. | <img src="photos/01_ribbon_wiring.png" width="160"/> |
| [laser_cut/](./laser_cut) | Contains the xTool .xcs files and CLI commands used to generate the interlocking cardboard enclosure with TabbedBoxMaker. | <img src="photos/05_enclosure_interior.png" width="160"/> |
| [photos/](./photos) | Contains build progression photos and demo videos from breadboard debugging to the finished prototype. | <img src="photos/06_all_components_inside.png" width="160"/> |

---

## Game modes
1. **Corner Finder:** A large stationary red square is spawned in one of the four corners. Pushing the foot pedal diagonally toward that corner flashes the screen green.
2. **Direction Matcher:** A large red square is moving slowly in one direction (up, down, left, or right). Pushing the pedal in the matching direction flashes green and spawns a new round.
3. **Target Hunting:** The player guides a small blue square around the screen to hit randomly spawned medium-sized yellow targets (which will cause a green flash and the instantiation of a new round).

---

## Bill of materials

| Part | Role | Approx. Cost |
| :--- | :--- | :---: |
| Adafruit ESP32 Feather V2 | our main microcontroller | ~$20 |
| 64x32 RGB LED Matrix (HUB75, P4) | a high-brightness display | ~$25 |
| QYF-860 Analog Joystick | directional input over two axes | ~$5 |
| Adafruit MAX98357A I2S Amp + Speaker | multisensory aspect - audio feedback & reward cues | ~$10 |
| 5V 4A Power Supply & Protoboard/Wiring | dedicated matrix power & soldering | ~$10 |
| PLA Filament & 4mm Cardboard | 3D-printed pedal & laser-cut box | ~$5 |
| **Total** | | **~$75** |

---

## Team & roles
- **Sahana R:** Researched CVI interface design and built the game layout, wrote the main C++ game loop, handled the HUB75 DMA library migration and 12-bit joystick calibration, designed the Onshape 3D CAD parts (specifically, the foot pedal and ESP32 mount), generated the tabbed enclosure via PowerShell, and ran spreadsheet and multimeter diagnostics during the initial hardware debugging phases.
- **Elaine M:** Researched components to design the hardware stack architecture, mapped the ESP32-to-HUB75 and MAX98357A pinouts, handled breadboard-to-protoboard soldering and wiring integration, assembled components into laser-cut box, and directed multimeter continuity debugging.

Mentored by **Professor Patrick Benfield** at UT Austin's Hello Maker Studio (College of Natural Sciences, High School Research Academy).

## Acknowledgments
Thanks to Professor Patrick Benfield and the Hello Maker Studio staff for lab access and guidance, the UT Austin undergraduate team whose initial research we built upon, Calvin and the staff at Rosedale School, and our morning HSRA cohort.

## Next steps...
- Upgrade the enclosure from 0.16" cardboard to laser-cut plywood with a 3D-printed bezel and clear acrylic screen cover so the Calvin Cube lasts in a classroom.
- Integrate a physical mode-switch button so teachers can change game levels without re-uploading code each time. (We might need a different microcontroller for this as we kind of ran out of pins).
- Log reaction times and target-hit accuracy across sessions to see if we can quantitatively measure visual-motor progress over time.

## References
- Chang, M. Y., Merabet, L. B., Borchert, M., et al. (2024). *Special Commentary: Cerebral/Cortical Visual Impairment Working Definition.* Ophthalmology, 131(12), 1359-1365.
- Perkins School for the Blind. (2021). *Understanding CVI: What it is & why it’s an enormous crisis.*

## License
MIT License (see dedicated GitHub file).

_*Calvin is a pseudonym._
