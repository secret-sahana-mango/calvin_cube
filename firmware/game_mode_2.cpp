#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <cie_luts.h>
#include <stdlib.h>
#include <time.h>

// ESP32 to HUB75 pin config (CONFIRMED WORKS)
#define R1_PIN 4
#define G1_PIN 26
#define B1_PIN 25
#define R2_PIN 27
#define G2_PIN 33
#define B2_PIN 14
#define A_PIN 15
#define B_PIN 32
#define C_PIN SDA
#define D_PIN SCL
#define E_PIN -1
#define LAT_PIN MOSI
#define OE_PIN SCK
#define CLK_PIN MISO

// QYF-860 joystick pins
#define JOY_X 34
#define JOY_Y 39

// Display setup
HUB75_I2S_CFG::i2s_pins _pins = {R1_PIN, G1_PIN, B1_PIN, R2_PIN, G2_PIN, B2_PIN, A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN};
MatrixPanel_I2S_DMA *dma_display = nullptr;
HUB75_I2S_CFG mxconfig(64, 32, 1, _pins);

// CVI High-Contrast Colors
uint16_t cvi_red;
uint16_t cvi_yellow;
uint16_t cvi_green;

// Game Object Specs (Massive size for visual anchoring)
const int LIGHT_SIZE = 12; 
float light_X = 26.0;
float light_Y = 10.0;

// Movement speeds (Slow and predictable for easy visual tracking)
float light_speed = 0.1; 
int move_direction = 0; // 0=Right, 1=Left, 2=Down, 3=Up

void setup() {
  srand(time(NULL));
  
  mxconfig.clkphase = true;
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_10M;
  
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  
  // High brightness to trigger visual curiosity
  dma_display->setBrightness8(160); 
  dma_display->clearScreen();

  // Define primary CVI color preferences
  cvi_red = dma_display->color565(255, 0, 0);
  cvi_yellow = dma_display->color565(255, 255, 0);
  cvi_green = dma_display->color565(0, 255, 0);
  
  move_direction = rand() % 4;
}

void loop() {
  dma_display->clearScreen();

  // 1. Move the single bright light slowly across the screen
  if (move_direction == 0) light_X += light_speed;
  else if (move_direction == 1) light_X -= light_speed;
  else if (move_direction == 2) light_Y += light_speed;
  else if (move_direction == 3) light_Y -= light_speed;

  // Screen boundaries - bounce back if it hits the wall
  if (light_X < 0) {light_X = 64 - LIGHT_SIZE;}
  if (light_Y < 0) {light_Y = 32 - LIGHT_SIZE;}
  if (light_X > (64 - LIGHT_SIZE)) { light_X = 0; }
  if (light_Y > (32 - LIGHT_SIZE)) { light_Y = 0; }

  // 2. Check if the child is pushing the joystick in the direction of the light
  int X_in = analogRead(JOY_X);
  int Y_in = analogRead(JOY_Y);
  bool correct_input = false;

  if (move_direction == 0 && X_in > 3500) correct_input = true;      // Moving Right & Pushed Right
  else if (move_direction == 1 && X_in < 1000) correct_input = true; // Moving Left & Pushed Left
  else if (move_direction == 2 && Y_in > 3500) correct_input = true; // Moving Down & Pushed Down
  else if (move_direction == 3 && Y_in < 1000) correct_input = true; // Moving Up & Pushed Up

  // 3. Reward Success! If they match the direction, flash green and change course
  if (correct_input) {
    // Immediate full screen flash of a preferred color as visual reward
    delay(200);
    dma_display->fillScreen(cvi_green);
    delay(350);
    dma_display->clearScreen();
    delay(200);

    // Pick a totally new random location and direction
    light_X = 4 + (rand() % (64 - LIGHT_SIZE - 8));
    light_Y = 4 + (rand() % (32 - LIGHT_SIZE - 8));
    move_direction = rand() % 4;

  }

  // Draw the single, giant target square
  dma_display->fillRect((int)light_X, (int)light_Y, LIGHT_SIZE, LIGHT_SIZE, cvi_red);
  
  delay(15); 
}
