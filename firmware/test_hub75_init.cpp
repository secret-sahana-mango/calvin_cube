#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <cie_luts.h>


//esp32 to hub75 pin config


//PIN 34 WILL NOT WORK (INPUT-ONLY)


#define R1_PIN 4   //A5 - This is also pin 4. It uses ADC2.
#define G1_PIN 26  //A0 - This is also DAC2, as well as pin 26. It uses ADC2.
#define B1_PIN 25  //A1 - This is also DAC1, as well as pin 25. It uses ADC2.


//A2 - This is also pin 34. It is input/ADC only. It uses ADC1.
//A3 - This is also pin 39. It is input/ADC only. It uses ADC1.
//A4 - This is also pin 36. It is input/ADC only. It uses ADC1.


/*The pin numbers for the I2C port (SDA, SCL), hardware UART (RX, TX), and SPI (SCK, MOSI, MISO) have changed from the original Feather ESP32. If your code has hardcoded use for those pins, you'll want to replace them either by the new numbers or change the code to use the 'pretty' names like SDA or SCK.*/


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


HUB75_I2S_CFG::i2s_pins _pins = { R1_PIN, G1_PIN, B1_PIN, R2_PIN, G2_PIN, B2_PIN, A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN };


//global variables declaration
MatrixPanel_I2S_DMA *dma_display = nullptr;


//set up module configuration
HUB75_I2S_CFG mxconfig(
  64,    // Module width
  32,    // Module height
  1,     // chain length
  _pins  // pin mapping
);


//colors array
uint16_t colors[6];
int colorCount;




void setup() {
  mxconfig.clkphase = true;                   //clock alligned to 3.3V thresholds
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_10M;  //lowers the clock speed to 10MHz; supposed to prevent decay over time??


  dma_display = new MatrixPanel_I2S_DMA(mxconfig);


  dma_display->begin();
  dma_display->setBrightness8(50);  //0-255
  dma_display->clearScreen();
 
  colors[0] = dma_display->color565(250, 0, 0);     // RED
  colors[1] = dma_display->color565(245, 172, 88);  // ORANGE
  colors[2] = dma_display->color565(250, 250, 0);   // YELLOW
  colors[3] = dma_display->color565(62, 212, 51);   // GREEN
  colors[4] = dma_display->color565(51, 134, 212);  // BLUE
  colors[5] = dma_display->color565(131, 81, 232);  // PURPLE


  colorCount = sizeof(colors) / sizeof(colors[0]);




  //dma_display->fillScreen(testPURPLE);
  //dma_display->drawPixel(63, 31, testGREEN);


}


void loop() {
  int rW = 6;
  int rH = 6;
  uint16_t rC;

//loop thru pixels & also loop thru colors -> mobile rainbow square
  for (int i = 0; i <= 64 - rW; i++) {
    for (int j = 0; j <= 32 - rH; j++) {
      dma_display -> clearScreen();
      rC = colors[(i+j) % colorCount];
      dma_display -> drawRect(i, j, rW, rH, rC);
      delay(40);
    }
  }
}
