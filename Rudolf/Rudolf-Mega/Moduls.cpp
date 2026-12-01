/*
 * Moduls.cpp
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#include <MaikOS.h>
#include "Moduls.h"


Relay relay;
Mode mode;
Telnetserver telnet;


#ifdef USE_GRB
GRB_Strip grb_strip1;
#endif



#ifdef USE_PIXEL
/********************** Pixel Strip ******************/

#define NUM_LEDS 90

#if defined ADAFRUIT

// When setting up the NeoPixel library, we tell it how many pixels,
// and which pin to use to send signals. Note that for older NeoPixel
// strips you might need to change the third parameter -- see the
// strandtest example for more information on possible values.
static Adafruit_NeoPixel strip(NUM_LEDS, PIXEL_STRIP_1_PIN, NEO_GRB + NEO_KHZ800);


#elif defined FASTLED

/* Declare the NeoPixel strip object:
*     * Argument 1 = Number of LEDs in the LED strip
*     * Argument 2 = Arduino pin number
*     * Argument 3 = LED strip color order
* 
* The FastLED_NeoPixel version uses template arguments instead of function
* arguments. Note the use of '<>' brackets!
* 
* You can switch between libraries by commenting out one of these two objects.
* In this example they should behave identically.
*/
// Adafruit_NeoPixel strip(NUM_LEDS, DATA_PIN, NEO_GRB);  // <- Adafruit NeoPixel version
static FastLED_NeoPixel<NUM_LEDS, PIXEL_STRIP_1_PIN, NEO_GRB> strip;      // <- FastLED NeoPixel version

//FastLED Version, not used to be compatible with adafruit neopixel lib
//CRGB strip[NUM_LEDS];

#else
#error ("no Pixelstrip Lib defined! use ADAFRUIT or FASTLED")
#endif

PixelStrip pixel_strip1;
Meter meter;

/********** END PIXEL STRIP *******************/
#endif



#ifdef USE_MATRIX
/********************* Matrix Display *******************/


#define MATRIX_WITH 30
#define MATRIX_HIGHT 7

#if defined ADAFRUIT

// MATRIX DECLARATION:
// Parameter 1 = width of NeoPixel matrix
// Parameter 2 = height of matrix
// Parameter 3 = pin number (most are valid)
// Parameter 4 = matrix layout flags, add together as needed:
//   NEO_MATRIX_TOP, NEO_MATRIX_BOTTOM, NEO_MATRIX_LEFT, NEO_MATRIX_RIGHT:
//     Position of the FIRST LED in the matrix; pick two, e.g.
//     NEO_MATRIX_TOP + NEO_MATRIX_LEFT for the top-left corner.
//   NEO_MATRIX_ROWS, NEO_MATRIX_COLUMNS: LEDs are arranged in horizontal
//     rows or in vertical columns, respectively; pick one or the other.
//   NEO_MATRIX_PROGRESSIVE, NEO_MATRIX_ZIGZAG: all rows/columns proceed
//     in the same order, or alternate lines reverse direction; pick one.
//   See example below for these values in action.
// Parameter 5 = pixel type flags, add together as needed:
//   NEO_KHZ800  800 KHz bitstream (most NeoPixel products w/WS2812 LEDs)
//   NEO_KHZ400  400 KHz (classic 'v1' (not v2) FLORA pixels, WS2811 drivers)
//   NEO_GRB     Pixels are wired for GRB bitstream (most NeoPixel products)
//   NEO_GRBW    Pixels are wired for GRBW bitstream (RGB+W NeoPixel products)
//   NEO_RGB     Pixels are wired for RGB bitstream (v1 FLORA pixels, not v2)
static Adafruit_NeoMatrix neomatrix(MATRIX_WITH,
                                    MATRIX_HIGHT,
                                    MATRIX_PIN_1,
                                    NEO_MATRIX_TOP +
                                    NEO_MATRIX_LEFT +
                                    NEO_MATRIX_ROWS +
                                    NEO_MATRIX_PROGRESSIVE,
                                    NEO_GRB +
                                    NEO_KHZ800);
Matrix matrix(&neomatrix, MATRIX_WITH, MATRIX_HIGHT);

#elif defined FASTLED

// https://learn.adafruit.com/adafruit-neopixel-uberguide/neomatrix-library
// MATRIX DECLARATION:
// Parameter 1 = width of EACH NEOPIXEL MATRIX (not total display)
// Parameter 2 = height of each matrix
// Parameter 3 = number of matrices arranged horizontally
// Parameter 4 = number of matrices arranged vertically
// Parameter 5 = pin number (most are valid)
// Parameter 6 = matrix layout flags, add together as needed:
//   NEO_MATRIX_TOP, NEO_MATRIX_BOTTOM, NEO_MATRIX_LEFT, NEO_MATRIX_RIGHT:
//     Position of the FIRST LED in the FIRST MATRIX; pick two, e.g.
//     NEO_MATRIX_TOP + NEO_MATRIX_LEFT for the top-left corner.
//   NEO_MATRIX_ROWS, NEO_MATRIX_COLUMNS: LEDs WITHIN EACH MATRIX are
//     arranged in horizontal rows or in vertical columns, respectively;
//     pick one or the other.
//   NEO_MATRIX_PROGRESSIVE, NEO_MATRIX_ZIGZAG: all rows/columns WITHIN
//     EACH MATRIX proceed in the same order, or alternate lines reverse
//     direction; pick one.
//   NEO_TILE_TOP, NEO_TILE_BOTTOM, NEO_TILE_LEFT, NEO_TILE_RIGHT:
//     Position of the FIRST MATRIX (tile) in the OVERALL DISPLAY; pick
//     two, e.g. NEO_TILE_TOP + NEO_TILE_LEFT for the top-left corner.
//   NEO_TILE_ROWS, NEO_TILE_COLUMNS: the matrices in the OVERALL DISPLAY
//     are arranged in horizontal rows or in vertical columns, respectively;
//     pick one or the other.
//   NEO_TILE_PROGRESSIVE, NEO_TILE_ZIGZAG: the ROWS/COLUMS OF MATRICES
//     (tiles) in the OVERALL DISPLAY proceed in the same order for every
//     line, or alternate lines reverse direction; pick one.  When using
//     zig-zag order, the orientation of the matrices in alternate rows
//     will be rotated 180 degrees (this is normal -- simplifies wiring).
//   See example below for these values in action.


#define NUM_MATRIX (MATRIX_WITH * MATRIX_HIGHT)

static CRGB matrix_leds[NUM_MATRIX];

FastLED_NeoMatrix *neomatrix = new FastLED_NeoMatrix(
    matrix_leds,
    MATRIX_WITH,
    MATRIX_HIGHT, 
    NEO_MATRIX_TOP +
    NEO_MATRIX_LEFT +
    NEO_MATRIX_ROWS +
    NEO_MATRIX_PROGRESSIVE);

Matrix matrix(neomatrix, MATRIX_WITH, MATRIX_HIGHT);

#else
#error ("no neomatrix type defined!")
#endif
/******************** MATRIX **********************/
#endif



void setup_modules()
{

#ifdef USE_GRB    
    grb_strip1.setup(&grb_strip1, GRB_STRIP_ROT, GRB_STRIP_GRUEN, GRB_STRIP_BLAU);
#else
    pinMode(GRB_STRIP_ROT, OUTPUT);
    pinMode(GRB_STRIP_GRUEN, OUTPUT);
    pinMode(GRB_STRIP_BLAU, OUTPUT);
    digitalWrite(GRB_STRIP_ROT, LOW);    // turn output to low
    digitalWrite(GRB_STRIP_GRUEN, LOW);    // turn output to low
    digitalWrite(GRB_STRIP_BLAU, LOW);    // turn output to low
#endif


#ifdef USE_PIXEL    
#if defined ADAFRUIT
    LOGP_LN("Use Adafruit Neopixel");
#elif defined FASTLED
    LOGP_LN("Use FastLED Neopixel");
    //FastLED Version, not used to be compatible with adafruit neopixel lib
    //FastLED.setDither( 0 );
    //FastLED.addLeds<NEOPIXEL, PIXEL_STRIP_1_PIN>(leds, NUM_LEDS);  // GRB ordering is assumed
#endif
    strip.begin();           // INITIALIZE NeoPixel strip object (REQUIRED)
    pixel_strip1.setup(&strip, NUM_LEDS);
    meter.setup(&pixel_strip1);
#else
    pinMode(PIXEL_STRIP_1_PIN, OUTPUT);
    digitalWrite(PIXEL_STRIP_1_PIN, LOW);    // turn output to low
#endif


#ifdef USE_MATRIX    
#if defined ADAFRUIT
    LOGP_LN("Use Adafruit Neomatrix");
#elif defined FASTLED
    LOGP_LN("Use FastLED Neomatrix");
    FastLED.addLeds<NEOPIXEL, MATRIX_PIN_1>(matrix_leds, NUM_MATRIX);
#endif
    matrix.setup();
#else
    pinMode(MATRIX_PIN_1, OUTPUT);
    digitalWrite(MATRIX_PIN_1, LOW);    // turn output to low
#endif    

}
