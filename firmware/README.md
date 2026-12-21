# Firmware & Hardware Test Sketches

Embedded C++ programs written in the Arduino IDE for the **Adafruit ESP32 Feather V2** to read analog joystick inputs and drive the **64x32 HUB75 RGB LED matrix**.

*(Note: Because a physical mode-switch button is still being integrated into the hardware, each game level currently runs as a standalone sketch.)*

## Progressive Game Modes

In order to reflect a young child's improving hand-eye coordination and skills, we decided to ___________________.

**[level1_corner_finder.cpp](level1_corner_finder.cpp)**
* **Level 1: Corner Finder**: In this level, a large (14x14), stationary red square is randomly spawned in one of the four corners of the display. The user must push the foot joystick diagonally toward the active corner in order to trigger a full-screen green reward flash and select a new corner.

**[level2_direction_matcher.cpp](level2_direction_matcher.cpp)**
* **Level 2: Direction Matcher** — Displays a large (`12x12`), high-brightness red square moving slowly in a set direction (Up, Down, Left, or Right). Pushing the joystick in the matching direction flashes the display green before spawning a new path.

**[`game_mode.cpp`](game_mode.cpp)**
* **Level 3: Target Hunting** *(this is our main active mode as it works the best!)* — Combines full 2D steering with collision detection. Guides a `4x4` blue player square using deadzone thresholds (`< 1500` and `> 3500`) to hit randomly spawned `8x8` yellow targets (`generateObstacle()`).

## Hardware Calibration & Diagnostic Tests

* **[`test_hub75_init.cpp`](test_hub75_init.cpp)** | **Display & Color Calibration Test** — Maps all 14 HUB75 pins to the Feather V2, sets `clkphase = true` and `i2sspeed = HZ_10M`, and sweeps a `6x6` color-cycling square across the `64x32` display to verify RGB channels and row addressing.
* **[`test_qyf_init.cpp`](test_qyf_init.cpp)** | **Joystick Serial Calibration Test** — Reads raw 12-bit analog values (`0–4095`) from the QYF-860 joystick (`GPIO 34` / `A2` for X, `GPIO 39` / `A3` for Y) and prints them to the Serial Monitor (`115200` baud) to measure resting ADC drift (`~2900`) and tune deadzones.

## Libraries & Board Setup

1. **Board:** Adafruit ESP32 Feather V2 (via Arduino ESP32 board package).
2. **Libraries:**
   * **`ESP32-HUB75-MatrixPanel-DMA`** (chosen over `PxMatrix`, which caused ESP32 SPI compilation errors and lacked flexible RGB pin definitions).
   * **`Adafruit GFX Library`** & **`Adafruit BusIO`**.
