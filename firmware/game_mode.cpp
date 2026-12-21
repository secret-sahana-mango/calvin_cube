#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <cie_luts.h>
#include <stdlib.h>
#include <time.h>


//esp32 to hub75 pin config (CONFIRMED WORKS)


#define R1_PIN 4   //A5 - This is also pin 4. It uses ADC2.
#define G1_PIN 26  //A0 - This is also DAC2, as well as pin 26. It uses ADC2.
#define B1_PIN 25  //A1 - This is also DAC1, as well as pin 25. It uses ADC2.


#define R2_PIN 27  //D27 - This is also pin 27. It uses ADC2.
#define G2_PIN 33  //D33 - This is also pin 33. It uses ADC1.
#define B2_PIN 14  //D14 - This is also pin 14. It uses ADC2. This pin may have some PWM signal output during boot but can then be used as desired.
#define A_PIN 15   //D15 - This is also pin 15. It uses ADC2. This pin may have some PWM signal output during boot but can then be used as desired.


#define B_PIN 32   //D32 - This is also pin 32. It uses ADC1.
#define C_PIN SDA  //not 23 anymore, shared with SDA (no I2C sensors allowed)
#define D_PIN SCL  //not 22 anymore, shared with SCL (no I2C sensors allowed)
#define E_PIN -1   //-1 means null i think??? --> not needed for this size


#define LAT_PIN MOSI  //NOT 19 ANYMORE, MOSI
#define OE_PIN SCK    //NOT 18 ANYMORE, SCK     **might need to move OE to GPIO16 if boot failure.
#define CLK_PIN MISO  //NOT 5 ANYMORE MISO


//QYF-860 to esp32 pin config
#define JOY_X 34  //A2
#define JOY_Y 39  //A3
//#define JOY_SW ____ (we did not define one for now)


//display setup
HUB75_I2S_CFG::i2s_pins _pins = { R1_PIN, G1_PIN, B1_PIN, R2_PIN, G2_PIN, B2_PIN, A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN };
MatrixPanel_I2S_DMA *dma_display = nullptr;


HUB75_I2S_CFG mxconfig(
  64,    // Module width
  32,    // Module height
  1,     // chain length
  _pins  // pin mapping
);


//color definiitons
uint16_t colors[6];
int colorNow = 0;
int colorCount;


//player position
float X_pos = 32.0;
float Y_pos = 16.0;
float moveSpeed = 0.4;


//obstacle position
float X_obs = 0;
float Y_obs = 0;


/*interprets user input to assign new obstacle coordinates*/
void moveSquare() {
  //new input
  int X_in = analogRead(JOY_X);
  int Y_in = analogRead(JOY_Y);
  colorNow++;  //for rainbow shifting


  //x movement (offset)
  if (X_in > 3500) {  //right
    X_pos += moveSpeed;
  } else if (X_in < 1500) {  //left
    X_pos -= moveSpeed;
  }


  //y movement (offset)
  if (Y_in > 3500) {  //down
    Y_pos += moveSpeed;
  } else if (Y_in < 1500) {  //up
    Y_pos -= moveSpeed;
  }


  //check bounds
  if (X_pos < 0) X_pos = 0;
  if (Y_pos < 0) Y_pos = 0;
  if (X_pos > 60) X_pos = 60;
  if (Y_pos > 28) Y_pos = 28;
}


/*checks for user-obstacle collision*/
bool checkCollision(float xP, float yP, float xO, float yO) {
  return (xP < xO + 8 && xO < xP + 4 && yP < yO + 8 && yO < yP + 4);
  //if 8x8 is too big need to modify for smaller size.
}


/*randomly decides new obstacle coordinates*/
void generateObstacle() {
  //randomly generate top left corner between (0,0) and (56,24)
  //("inclusively modded" by max - min + 1)
  do {
    X_obs = rand() % 57;
    Y_obs = rand() % 25;
  } while (checkCollision(X_pos, Y_pos, X_obs, Y_obs));
}


void setup() {
  srand(time(NULL));  //random seed based on time


  //dont mess with this stuff
  mxconfig.clkphase = true;                   //clock alligned to 3.3V thresholds
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_10M;  //lowers the clock speed to 10MHz; supposed to prevent decay over time??


  //initialize & refresh display
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  dma_display->setBrightness8(50);  //0-255
  dma_display->clearScreen();


  //assign colors
  colors[0] = dma_display->color565(250, 0, 0);     // RED
  colors[1] = dma_display->color565(245, 172, 88);  // ORANGE
  colors[2] = dma_display->color565(250, 250, 0);   // YELLOW
  colors[3] = dma_display->color565(62, 212, 51);   // GREEN
  colors[4] = dma_display->color565(51, 134, 212);  // BLUE
  colors[5] = dma_display->color565(131, 81, 232);  // PURPLE
  colorCount = sizeof(colors) / sizeof(colors[0]);
  //**useful: colors[colorNow / 25 % colorCount]


  //generate first obstacle
  generateObstacle();
}


void loop() {
  //clear last frame
  dma_display->clearScreen();


  //plan new frame
  moveSquare();
  if (checkCollision(X_pos, Y_pos, X_obs, Y_obs)) generateObstacle();


  //show new frame
  dma_display->fillRect((int)X_obs, (int)Y_obs, 8, 8, colors[2]);
  dma_display->fillRect((int)X_pos, (int)Y_pos, 4, 4, colors[4]);


  delay(20);
}
