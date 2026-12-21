#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <cie_luts.h>


//QYF-860


#define JOY_X 34 //A2
#define JOY_Y 39 //A3
//#define JOY_SW 27




//BASIC PARAMETERS
void setup() {


  Serial.begin(115200);
  analogReadResolution(12);


}


void loop() {

  //show me where the joystock is so i can watch it moving & figure out whether it is calibrated to zero or not.

  int x_in = analogRead(JOY_X);
  int y_in = analogRead(JOY_Y);


  Serial.print("X: ");
  Serial.println(x_in);
  Serial.print("Y: ");
  Serial.println(y_in);


  delay(100);


}
