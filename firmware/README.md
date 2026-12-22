# Firmware & Hardware Test Sketches

These are the embedded C++ programs written into the Arduino IDE for the **Adafruit ESP32 Feather V2** to read analog joystick inputs and drive the **64x32 HUB75 RGB LED matrix**.


## Game Modes - Individual and Unified

In order to reflect the combination of a young child's improving hand-eye coordination and skills, a patient with CVI's need for simple but bright visual interfaces, and a need for task-based motivation, we decided to make the main loop of our interface a series of basic geometric games progressing in difficulty.

**[Level 1: Corner Finder](game_mode_1.cpp)**: In this level, a large (14x14), stationary red square is randomly spawned in one of the four corners of the display. The user must push the foot joystick diagonally toward the active corner in order to trigger a full-screen green reward flash and select a new corner.

**[Level 2: Direction Matcher](game_mode_2.cpp.cpp)**: A large (12x12), high-brightness red square is moving slowly in a set direction (Up, Down, Left, or Right). Pushing the joystick in the matching direction flashes the display green before spawning a new random direction for the red square.

**[Level 3: Target Hunting](game_mode.cpp)**: (this is our main active mode as it works the best!)* This level combines 2D steering with collision detection! The player guides a small (4x4) blue player square to hit randomly spawned 8x8 yellow targets.

*(Note: Because a physical mode-switch button is still being integrated into the hardware, we also provided each game level as a standalone sketch.)*

However, we also have a (work in progress) unified game mode which displays a start menu and allows the user to choose a level: **[Unified Game Mode](unified_game_modes.cpp)**

## Hardware Calibration & Diagnostic Tests

**[Display & Color Calibration Test: `test_hub75_init.cpp`](test_hub75_init.cpp)**
* This was our initial test to map the HUB75 to ESP32 pins.

**[Joystick Serial Calibration Test: `test_qyf_init.cpp`](test_qyf_init.cpp)**
* In order to measure the resting drift of the controller, this test reads raw 12-bit analog values from the QYF-860 joystick and prints them to the Serial Monitor. We used this to tune our 'deadzones'.

## Libraries & Board Setup

1. **Board:** Adafruit ESP32 Feather V2 (via Arduino ESP32 board package).
2. **Libraries:**
   * **ESP32-HUB75-MatrixPanel-DMA** (chose this over PxMatrix, which caused compilation errors with the ESP32 SPI and also didn't allow us to customize our RGB pin definitions).
   * **Adafruit GFX Library** & **Adafruit BusIO** :D.
