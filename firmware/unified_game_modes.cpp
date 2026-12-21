/*------------------------------
this integrates all 3 of the game modes with a menu allowing you to select which game mode you'd like.
 -> note: this does not work fully yet since the user cannot exit a game mode once they have started it.
 -> tried to make this part of the game -> figured it is too complex for a young user -> we would prolly need to add a sort of clear exit button on our device.
-------------------------------*/

//common configuration
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h> 
#include <cie_luts.h> 
#include <stdlib.h> 
#include <time.h>

// esp32 to hub75 pin config (CONFIRMED WORKS)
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

// QYF-860 to esp32 pin config
#define JOY_X 34
#define JOY_Y 39

// display setup
HUB75_I2S_CFG::i2s_pins _pins = {R1_PIN, G1_PIN, B1_PIN, R2_PIN, G2_PIN, B2_PIN, A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN };
MatrixPanel_I2S_DMA *dma_display = nullptr;

HUB75_I2S_CFG mxconfig(64, 32, 1, _pins);

uint16_t red, yellow, green, blue;
int title_scroll_X = 64;

//mode info
enum Mode {
  MAIN_MENU,
  LEVEL1,
  LEVEL2,
  LEVEL3
};

Mode currentMode = MAIN_MENU;
int selected_menu_item = 1; //one for each level

/*-------------
---------------
      SPECIFICALLY LEVEL 1 VARIABLES
---------------
---------------*/
int l1_target_corner = 0; //(top left)
const int l1_BOX_SIZE = 14; 


/*-------------
---------------
    SPECIFICALLY LEVEL 2 VARIABLES
---------------
---------------*/

const int l2_LIGHT_SIZE = 12; 
float l2_light_X = 26.0;
float l2_light_Y = 10.0;
float l2_light_speed = 0.1; 
int l2_dir = 0; // 0=Right, 1=Left, 2=Down, 3=Up


/*-------------
---------------
    SPECIFICALLY LEVEL 3 VARIABLES & FUNCTIONS
---------------
---------------*/

bool first = true;
float X_pos = 32.0;
float Y_pos = 16.0;
float moveSpeed = 0.4;
float X_obs = 0;
float Y_obs = 0;
unsigned long lastFrameTime = 0;


void moveSquare() {
  int X_in = analogRead(JOY_X);
  int Y_in = analogRead(JOY_Y);
  
  if (X_in > 3500) X_pos += moveSpeed;
  else if (X_in < 1500) X_pos -= moveSpeed;

  if (Y_in > 3500) Y_pos += moveSpeed;
  else if (Y_in < 1500) Y_pos -= moveSpeed;

  if (X_pos < 0) X_pos = 0;
  if (Y_pos < 0) Y_pos = 0;
  if (X_pos > 60) X_pos = 60;
  if (Y_pos > 28) Y_pos = 28;
}

bool checkCollision(float xP, float yP, float xO, float yO) {
  return (xP < xO + 8 && xO < xP + 4 && yP < yO + 8 && yO < yP + 4);
}

void generateObstacle() {
  if (!first) {
    dma_display->fillRect((int)X_obs, (int)Y_obs, 8, 8, red);
    dma_display->fillRect((int)X_pos, (int)Y_pos, 4, 4, blue);
    delay(1000);
  } else {first = false;}
  
  do {
    X_obs = rand() % 57;
    Y_obs = rand() % 25;
  }
  while (checkCollision(X_pos, Y_pos, X_obs, Y_obs));

}

void l1_initiate(){
  l1_target_corner = rand() % 4;
}
void l1_loop(){
  dma_display->clearScreen();

  //draw target in the active corner
  int x = 0, y = 0;
  if (l1_target_corner == 1) x = 64 - l1_BOX_SIZE;        // Top-Right
  else if (l1_target_corner == 2) y = 32 - l1_BOX_SIZE;   // Bottom-Left
  else if (l1_target_corner == 3) { x = 64 - l1_BOX_SIZE; y = 32 - l1_BOX_SIZE; } // Bottom-Right

  dma_display->fillRect(x, y, l1_BOX_SIZE, l1_BOX_SIZE, red);

  //read Joystick
  int X_in = analogRead(JOY_X);
  int Y_in = analogRead(JOY_Y);
  bool success = false;

  // Check if joystick matches the active corner
  if (l1_target_corner == 0 && X_in < 1500 && Y_in < 1500) success = true; // Up-Left
  if (l1_target_corner == 1 && X_in > 3000 && Y_in < 1500) success = true; // Up-Right
  if (l1_target_corner == 2 && X_in < 1500 && Y_in > 3000) success = true; // Down-Left
  if (l1_target_corner == 3 && X_in > 3000 && Y_in > 3000) success = true; // Down-Right

  if (success) {
    //reward
    dma_display->fillScreen(green);
    delay(300);
    
    //regenerate
    int next_corner;
    do { next_corner = rand() % 4; } while (next_corner == l1_target_corner);
    l1_target_corner = next_corner;
  }
  delay(40);

}

void l2_initiate(){
  l2_dir = rand() % 4;
}
void l2_loop(){
  
  dma_display->clearScreen();

  //1. move the single bright light slowly across the screen
  if (l2_dir == 0) l2_light_X += l2_light_speed;
  else if (l2_dir == 1) l2_light_X -= l2_light_speed;
  else if (l2_dir == 2) l2_light_Y += l2_light_speed;
  else if (l2_dir == 3) l2_light_Y -= l2_light_speed;

  //Screen boundaries; bounce back if it hits the wall
  if (l2_light_X < 0) {l2_light_X = 64 - l2_LIGHT_SIZE;}
  if (l2_light_Y < 0) {l2_light_Y = 32 - l2_LIGHT_SIZE;}
  if (l2_light_X > (64 - l2_LIGHT_SIZE)) { l2_light_X = 0; }
  if (l2_light_Y > (32 - l2_LIGHT_SIZE)) { l2_light_Y = 0; }

  //2. Check if the user is pushing the joystick in the direction of the light
  int X_in = analogRead(JOY_X);
  int Y_in = analogRead(JOY_Y);
  bool correct_input = false;

  if (l2_dir == 0 && X_in > 3500) correct_input = true;      // Moving Right & Pushed Right
  else if (l2_dir == 1 && X_in < 1000) correct_input = true; // Moving Left & Pushed Left
  else if (l2_dir == 2 && Y_in > 3500) correct_input = true; // Moving Down & Pushed Down
  else if (l2_dir == 3 && Y_in < 1000) correct_input = true; // Moving Up & Pushed Up

  //3. Reward Success! If they match the direction, flash green and change course
  if (correct_input) {
    // Immediate full screen flash of a preferred color as visual reward
    delay(200);
    dma_display->fillScreen(green);
    delay(350);
    dma_display->clearScreen();
    delay(200);

    // Pick a totally new random location and direction
    l2_light_X = 4 + (rand() % (64 - l2_LIGHT_SIZE - 8));
    l2_light_Y = 4 + (rand() % (32 - l2_LIGHT_SIZE - 8));
    l2_dir = rand() % 4;

  }

  //draw a  single, giant target square
  dma_display->fillRect((int)l2_light_X, (int)l2_light_Y, l2_LIGHT_SIZE, l2_LIGHT_SIZE, red);
  
  delay(15); 
}

void l3_initiate(){
  first = true;
  generateObstacle();
}
void l3_loop(){
  //clear old frame
  dma_display->clearScreen();

  //plan movements
  moveSquare();
  if (checkCollision(X_pos, Y_pos, X_obs, Y_obs)) generateObstacle();

  //show new frame
  dma_display->fillRect((int)X_obs, (int)Y_obs, 8, 8, red);
  dma_display->fillRect((int)X_pos, (int)Y_pos, 4, 4, blue);
  delay(20);
}

void main_menu_loop(int X_in, int Y_in){

  //clear screen

  dma_display->clearScreen(); 


  // 1. Draw the "'Scrolling White Title" at the top (Y = 1)
  dma_display->setTextSize(1);
  dma_display->setTextColor(dma_display->color565(255, 255, 255)); // White text
  dma_display->setCursor(64, 1);
  dma_display->print("welcome!");

  //easily change colors selected/deselected
  uint16_t deselected_color = dma_display->color565(255, 255, 255);   // Red
  uint16_t selected_color   = dma_display->color565(0, 0, 255);   // Blue

  // 2. Render Vertical List Options (Y positions: 11, 18, 25)
  // Level 1 Option
  dma_display->setCursor(14, 11);
  dma_display->setTextColor(selected_menu_item == 1 ? selected_color : deselected_color);
  dma_display->print("Level 1");

  // Level 2 Option
  dma_display->setCursor(14, 18);
  dma_display->setTextColor(selected_menu_item == 2 ? selected_color : deselected_color);
  dma_display->print("Level 2");

  // Level 3 Option
  dma_display->setCursor(14, 25);
  dma_display->setTextColor(selected_menu_item == 3 ? selected_color : deselected_color);
  dma_display->print("Level 3");

  // 3. Process Joystick Vertical Movement Controls (Push UP or DOWN gently)

  if (Y_in < 500 && X_in > 1500 && X_in < 3000) { 
    selected_menu_item--;
    if (selected_menu_item < 1) selected_menu_item = 3;
    delay(500);
  }
  else if (Y_in > 3800 && X_in > 1500 && X_in < 3000) { 
    selected_menu_item++;
    if (selected_menu_item > 3) selected_menu_item = 1;
    delay(500);
  }

  // 4. Launch Selected Game Mode when pushing all the way RIGHT
  if (X_in > 4000) {
    delay(500);
    if (X_in > 4000) {
      if (selected_menu_item == 1) {
        currentMode = LEVEL1;
        l1_initiate();
      } else if (selected_menu_item == 2) {
        currentMode = LEVEL2;
        l2_initiate();
      } else if (selected_menu_item == 3) {
        currentMode = LEVEL3;
        l3_initiate();
      }
    }
    delay(500); 
  }
  delay(15);
}


void setup() {

  //processing settings
  srand(time(NULL));
  mxconfig.clkphase = true;
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_10M;

  //begin the display
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();

  //decide brightness **MODIFY LATER BASED ON DIRECT TEStiNG!!!**
  dma_display->setBrightness8(30);
  
  //initiate colors
  red = dma_display->color565(255, 0, 0);
  yellow = dma_display->color565(255, 255, 0);
  green = dma_display->color565(0, 255, 0);
  blue = dma_display->color565(0,0,255);

}

void loop() {
  // put your main code here, to run repeatedly:
  int X_in = analogRead(JOY_X);
  int Y_in = analogRead(JOY_Y);

  if (currentMode == MAIN_MENU) main_menu_loop(X_in, Y_in);
  else if (currentMode == LEVEL1) l1_loop();
  else if (currentMode == LEVEL2) l2_loop();
  else if (currentMode == LEVEL3) l3_loop();

}
