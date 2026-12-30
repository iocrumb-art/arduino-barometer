#include <vector>
#include <algorithm>
#include <Wire.h>
#include <SPI.h>
#include "Adafruit_BME680.h"
#include "Arduino_LED_Matrix.h"
#include "LedMatrixNumbers.h"

ArduinoLEDMatrix matrix;
#define PROGRAM_LOAD_DELAY 6


float baroprev;
float baroprev1;
float baroprev2;
float baroprev3;
float baroprev4;
float baroprev5;
float baroprev6;
float baroprev7;
float baroprev8;
float baroprev9;
float baroprev10;

Adafruit_BME680 bme(&Wire1);

void displayClock(int time, int shiftRow, int shiftCol)
{
  switch (time)
  {
    case 0:
      zeroSmall(shiftRow, shiftCol);
      break;
    case 1: 
      oneSmall(shiftRow, shiftCol);
      break;
    case 2: 
      twoSmall(shiftRow, shiftCol);
      break;
    case 3: 
      threeSmall(shiftRow, shiftCol);
      break;
    case 4: 
      fourSmall(shiftRow, shiftCol);
      break;
    case 5: 
      fiveSmall(shiftRow, shiftCol);
      break;
    case 6: 
      sixSmall(shiftRow, shiftCol);
      break;
    case 7: 
      sevenSmall(shiftRow, shiftCol);
      break;
    case 8: 
      eightSmall(shiftRow, shiftCol);
      break;
    case 9: 
      nineSmall(shiftRow, shiftCol);
      break;
    default: clear();
  }
  matrix.renderBitmap(frame, 8, 12);
}


void minusIndicator(int second)
{
  
  // digit0  digit2  digit3

  if (second == 0) frame[0][2]    = 1;
  matrix.renderBitmap(frame, 8, 12);

  if (second == 2) frame[0][6]    = 1;
  matrix.renderBitmap(frame, 8, 12);

  if (second == 3) frame[0][10]    = 1;
  matrix.renderBitmap(frame, 8, 12);

}

void tensIndicator(int digitplace)
{

  // digit0  digit2  digit3

  if (digitplace == 0) frame[7][2]    = 1;
  matrix.renderBitmap(frame, 8, 12);

  if (digitplace == 2) frame[7][6]    = 1;
  matrix.renderBitmap(frame, 8, 12);

  if (digitplace == 3) frame[7][10]    = 1;
  matrix.renderBitmap(frame, 8, 12);

  // if digit > 20 for 24-hour 
  if (digitplace == 4) {
    frame[7][2]    = 1;
    frame[7][3]    = 1;
  }
  matrix.renderBitmap(frame, 8, 12);

}

void BaroIndicator(float barovalue, int pos)
{
if (barovalue >= 1023 ) {
  //print8
  frame[0][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}
if (barovalue >= 1018 && barovalue < 1023 ) {
  //print7
  frame[1][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}
if (barovalue >= 1013 && barovalue < 1018) {
  //print6
  frame[2][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}
if (barovalue >= 1009 && barovalue < 1013 ) {
  //print5
  frame[3][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}
if (barovalue >= 1004 && barovalue < 1009 ) {
  //print4
  frame[4][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}
if (barovalue >= 999 && barovalue < 1004 ) {
  //print3
  frame[5][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}
if (barovalue >= 994 && barovalue < 999 ) {
  //print2
  frame[6][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}
if (barovalue < 994 ) {
  //print1
  frame[7][pos]    = 1;
  matrix.renderBitmap(frame, 8, 12);
}

}




void setup() {
  matrix.begin();
  Wire1.begin();
  Serial.begin(9600);
  while ( !Serial ) delay(100);   // wait for native usb
  Serial.println(F("BMP280 Sensor event test"));

  if (!bme.begin()) {
    Serial.println("Could not find a valid BME680 sensor, check wiring!");
    while (1);
  }

  // Set up oversampling and filter initialization
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(0, 0); // disable

}


void loop() {

  if (! bme.performReading()) {
    Serial.println("Failed to perform reading :(");
    return;
  }
 
 // adjust to sea level
 // 728 feet = 222 m   222 / 8 = 27 hPa
 // 1140 feet = 347.5 m   347.5 / 8 = 43.44 hPa

 float baro = ((bme.pressure /100.0) + 43.44 );

if ((baroprev == 0) && (baro > 0)) { 
    // first run; wait before collecting 2nd reading
    baroprev = baro;
    delay(10800000);    // 3 hours

} else {

// //////////////////////////////////////////////////////////////////
//  3-hour display loop
// //////////////////////////////////////////////////////////////////

for (int displayloop = 1; displayloop <= 540; ++displayloop) {

 clear();

 if (baroprev3 > 0) {
 // 12-hour change
    // see if bigger than 20
    if (((baroprev3 - baro) >= 20) && (baroprev3 - baro) < 30) {
      displayClock(round(fabs(baroprev3 - (baro + 20))), 2, 1);
      tensIndicator(4);
      if ((baroprev3 - (baro+20)) > 0 && ((round(baroprev3 - (baro+20))) > 0)) {
        minusIndicator(0);
      }
    }
    // see if bigger than 10
    if (((baroprev3 - baro) >= 10) && (baroprev3 - baro) < 20) {
      displayClock(round(fabs(baroprev3 - (baro + 10))), 2, 1);
      tensIndicator(0);   
      if ((baroprev3 - (baro+10)) > 0 && ((round(baroprev3 - (baro+10))) > 0)) {
        minusIndicator(0);
      }
    } else {
      displayClock(round(fabs(baroprev3 - baro)), 2, 1);
      // see if minus sign needed
      if ((baroprev3 - baro) > 0 && ((round(baroprev3 - baro)) > 0)) {
       minusIndicator(0);
      }
    }
 }


 if (baroprev1 > 0) {
 // 6-hour change
    if (((baroprev1 - baro) >= 10) && (baroprev1 - baro) < 20) {
      displayClock(round(fabs(baroprev1 - (baro + 10))), 2, 5);
      tensIndicator(2);
      if ((baroprev1 - (baro+10)) > 0 && ((round(baroprev1 - (baro+10))) > 0)) {
        minusIndicator(2);
      }
    } else {
      displayClock(round(fabs(baroprev1 - baro)), 2, 5);
      // see if minus sign needed
      if ((baroprev1 - baro) > 0 && ((round(baroprev1 - baro)) > 0)) {
       minusIndicator(2);
      }
    }
 }


 if (baroprev > 0) {
 // 3-hour change
    if (((baroprev - baro) >= 10) && (baroprev - baro) < 20) {
      displayClock(round(fabs(baroprev - (baro + 10))), 2, 9);
      tensIndicator(3);
      if ((baroprev - (baro+10)) > 0 && ((round(baroprev - (baro+10))) > 0)) {
        minusIndicator(3);
      }
    } else {
     displayClock(round(fabs(baroprev - baro)), 2, 9);
     // see if minus sign needed
     if ((baroprev - baro) > 0 && ((round(baroprev - baro)) > 0)) {
       minusIndicator(3);
     }
   }
}

 // delay 8 sec
 delay(7990);
 clear();

// display numeric hPa

int barointeger = round(baro) ;
std::vector<int> digits;
while (barointeger > 0) {
    digits.push_back(barointeger % 10); // get last digit
    barointeger /= 10;                  // remove it
};
std::reverse(digits.begin(), digits.end());
if (digits[0] == 9) {
displayClock(digits[0], 2, 1);
displayClock(digits[1], 2, 5);
displayClock(digits[2], 2, 9);
} else {
// create 1 in col 0
BaroIndicator(995,0);
BaroIndicator(1000,0);
BaroIndicator(1005,0);
BaroIndicator(1009,0);
BaroIndicator(1015,0);
displayClock(digits[1], 2, 1);
displayClock(digits[2], 2, 5);
displayClock(digits[3], 2, 9);
}

 // delay 5 sec
 delay(4990);
 clear();

 // display line graph

 if (baroprev10 > 0) {BaroIndicator(baroprev10,0);}  // 33-hour ago
 if (baroprev9 > 0) {BaroIndicator(baroprev9,1);}  // 30-hour ago
 if (baroprev8 > 0) {BaroIndicator(baroprev8,2);}  // 27-hour ago
 if (baroprev7 > 0) {BaroIndicator(baroprev7,3);}  // 24-hour ago
 if (baroprev6 > 0) {BaroIndicator(baroprev6,4);}  // 21-hour ago
 if (baroprev5 > 0) {BaroIndicator(baroprev5,5);}  // 18-hour ago
 if (baroprev4 > 0) {BaroIndicator(baroprev4,6);}  // 15-hour ago
 if (baroprev3 > 0) {BaroIndicator(baroprev3,7);}  // 12-hour ago
 if (baroprev2 > 0) {BaroIndicator(baroprev2,8);}  // 9-hour ago
 if (baroprev1 > 0) {BaroIndicator(baroprev1,9);}  // 6-hour ago
 if (baroprev > 0) {BaroIndicator(baroprev,10);}  // 3-hour ago
 BaroIndicator(baro,11);                          // now

 // delay 7 sec
 delay(6990);

}   // end displayloop

// //////////////////////////////////////////////////////////////////
// //////////////////////////////////////////////////////////////////

 
 // copy prev values
 //

 if (baroprev9 > 0) {
   baroprev10 = baroprev9;
 }
 if (baroprev8 > 0) {
   baroprev9 = baroprev8;
 }
 if (baroprev7 > 0) {
   baroprev8 = baroprev7;
 }
 if (baroprev6 > 0) {
   baroprev7 = baroprev6;
 }
 if (baroprev5 > 0) {
   baroprev6 = baroprev5;
 }
 if (baroprev4 > 0) {
   baroprev5 = baroprev4;
 }
 if (baroprev3 > 0) {
   baroprev4 = baroprev3;
 }
 if (baroprev2 > 0) {
   baroprev3 = baroprev2;
 }
 if (baroprev1 > 0) {
   baroprev2 = baroprev1;
 }
 if (baroprev > 0) {
   baroprev1 = baroprev;
 }
 if (baro > 0) {
   baroprev = baro;
 }

}    // first-run else loop

}    // main loop

