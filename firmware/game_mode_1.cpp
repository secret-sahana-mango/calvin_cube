#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <stdlib.h>
#include <time.h>

#define R1_PIN 4  // (Pins remain identical to your working setup)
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

#define JOY_X 34
#define JOY_Y 39

HUB75_I2S_CFG::i2s_pins _pins = {R1_PIN, G1_PIN, B1_PIN, R2_PIN, G2_PIN, B2_PIN, A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN};
MatrixPanel_I2S_DMA *dma_display = nullptr;
HUB75_I2S_CFG mxconfig(64, 32, 1, _pins);

uint16_t cvi_red, cvi_yellow, cvi_green;
int target_corner = 0; // 0=Top-Left, 1=Top-Right, 2=Bottom-Left, 3=Bottom-Right
const int BOX_SIZE = 14; // Massive target box

void setup() {
  srand(time(NULL));
  mxconfig.clkphase = true;
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_10M;
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  dma_display->setBrightness8(30);
  
  cvi_red = dma_display->color565(255, 0, 0);
  cvi_yellow = dma_display->color565(255, 255, 0);
  cvi_green = dma_display->color565(0, 255, 0);
  
  target_corner = rand() % 4;
}

void loop() {
  dma_display->clearScreen();

  // Draw target in the active corner
  int x = 0, y = 0;
  if (target_corner == 1) x = 64 - BOX_SIZE;        // Top-Right
  else if (target_corner == 2) y = 32 - BOX_SIZE;   // Bottom-Left
  else if (target_corner == 3) { x = 64 - BOX_SIZE; y = 32 - BOX_SIZE; } // Bottom-Right

  dma_display->fillRect(x, y, BOX_SIZE, BOX_SIZE, cvi_red);

  // Read Joystick
  int X_in = analogRead(JOY_X);
  int Y_in = analogRead(JOY_Y);
  bool success = false;

  // Check if joystick matches the active corner
  if (target_corner == 0 && X_in < 1500 && Y_in < 1500) success = true; // Up-Left
  if (target_corner == 1 && X_in > 3000 && Y_in < 1500) success = true; // Up-Right
  if (target_corner == 2 && X_in < 1500 && Y_in > 3000) success = true; // Down-Left
  if (target_corner == 3 && X_in > 3000 && Y_in > 3000) success = true; // Down-Right

  if (success) {
    //reward
    dma_display->fillScreen(cvi_green);
    delay(300);
    
    // regenerate
    int next_corner;
    do { next_corner = rand() % 4; } while (next_corner == target_corner);
    target_corner = next_corner;
  }
  delay(40);
}
