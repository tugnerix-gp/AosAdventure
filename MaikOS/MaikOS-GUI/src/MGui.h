#ifndef MGUI_H_
#define MGUI_H_

// select TFTLCD Library

/* Adafruit TFTLCD_
 * does not support 3.5" Displays
 * is around 2k smaller than MCUFRIEND_kbv
 */
//#define LIB_ADAFRUIT_TFTLCD   

/* MCUFRIEND_kbv
 * support for all Displays
 */
#define LIB_MCUFRIEND_KBV

/* LCDWIKI_KBV
 * is not useable because it uses its own LCDWIKI_GUI functions
 */

#include <Arduino.h>
#include <DebugPrint.h>
#include <MOS_DisplayOptions.h>
#ifdef LIB_ADAFRUIT_TFTLCD
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_TFTLCD.h> // Hardware-specific library
#endif
#ifdef LIB_MCUFRIEND_KBV
#include <Adafruit_GFX.h>    // Core graphics library
#include <MCUFRIEND_kbv.h>   // Hardware-specific library
#endif
#include <TouchScreen.h>
#include <Task.h>
#include "MScreen.h"

// Anbindung TFT parallel 8 Bit 2-9 

// When using the BREAKOUT BOARD only, use these 8 data lines to the LCD:
// For the Arduino Uno, Duemilanove, Diecimila, etc.:
//   D0 connects to digital pin 8  (Notice these are
//   D1 connects to digital pin 9   NOT in order!)
//   D2 connects to digital pin 2
//   D3 connects to digital pin 3
//   D4 connects to digital pin 4
//   D5 connects to digital pin 5
//   D6 connects to digital pin 6
//   D7 connects to digital pin 7
// For the Arduino Mega, use digital pins 22 through 29
// (on the 2-row header at the end of the board).

// Anbindung TFT Control Signals A0 - A4

// The control pins for the LCD can be assigned to any digital or
// analog pins...but we'll use the analog pins as this allows us to
// double up the pins with the touch screen (see the TFT paint example).
#define LCD_RD A0 // LCD Read goes to Analog 0
#define LCD_WR A1 // LCD Write goes to Analog 1
#define LCD_CD A2 // Command/Data goes to Analog 2
#define LCD_CS A3 // Chip Select goes to Analog 3

#define LCD_RESET A4 // Can alternately just connect to Arduino's reset pin


// Touch Screen
//=============

#if !defined LANDSCAPE
#define PORTRAIT
#endif


// Touch Screen Eck Punkte default Werte fuer TOUCH_SCREEN_28_TFTLCD_ELEGOO
//#define TS_MIN_X 150
//#define TS_MIN_Y 120
//#define TS_MAX_X 920
//#define TS_MAX_Y 940

#ifdef TOUCH_SCREEN_28_TFTLCD_ELEGOO_HSD028309
#define TOUCH_SCREEN_PIN_SETTING_1
#ifdef LANDSCAPE
#define TS_MIN_X 100
#define TS_MIN_Y 120
#define TS_MAX_X 950
#define TS_MAX_Y 950
#else
#define TS_MIN_X 120
#define TS_MIN_Y 100
#define TS_MAX_X 950
#define TS_MAX_Y 950
#endif
#endif

#ifdef TOUCH_SCREEN_35_TFTLCD_HSD035577A7
#define TOUCH_SCREEN_PIN_SETTING_1
#ifdef LANDSCAPE
#define TS_MIN_X 80
#define TS_MIN_Y 120
#define TS_MAX_X 950
#define TS_MAX_Y 900
#else
#define TS_MIN_X 120
#define TS_MIN_Y 80
#define TS_MAX_X 900
#define TS_MAX_Y 950
#endif
#endif


#ifdef TOUCH_SCREEN_35_TFTLCD_EM3637_01
#define TOUCH_SCREEN_PIN_SETTING_2
#ifdef LANDSCAPE
#define TS_MIN_X 160
#define TS_MIN_Y 160
#define TS_MAX_X 950
#define TS_MAX_Y 920
#else
#define TS_MIN_X 160
#define TS_MIN_Y 160
#define TS_MAX_X 920
#define TS_MAX_Y 950
#endif
#endif

#ifdef TOUCH_SCREEN_PIN_SETTING_1
#ifdef LANDSCAPE
#define XP 9   // can be a digital pin
#define XM A3  // must be an analog pin, use "An" notation!
#define YP A2  // must be an analog pin, use "An" notation!
#define YM 8   // can be a digital pin
#else
#define XP 8   // can be a digital pin
#define XM A2  // must be an analog pin, use "An" notation!
#define YP A3  // must be an analog pin, use "An" notation!
#define YM 9   // can be a digital pin
#endif
#endif

#ifdef TOUCH_SCREEN_PIN_SETTING_2
#ifdef LANDSCAPE
#define XP 7   // can be a digital pin
#define XM A1  // must be an analog pin, use "An" notation!
#define YP A2  // must be an analog pin, use "An" notation!
#define YM 6   // can be a digital pin
#else
#define XP 6   // can be a digital pin
#define XM A2  // must be an analog pin, use "An" notation!
#define YP A1  // must be an analog pin, use "An" notation!
#define YM 7   // can be a digital pin
#endif
#endif



#define MINPRESSURE 10
#define MAXPRESSURE 1000


// Assign human-readable names to some common 16-bit color values:
#define	BLACK   0x0000
#define	BLUE    0x001F
#define	RED     0xF800
#define	GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF

#define GREY       0xB5B6
#define LIGHTBLUE  0x56bf
#define LIGHTRED   0xfb0c
#define DARKGREEN  0x0420
#define ORANGE     0xff00
#define DARKGREY   0x3186

#define FG_COLOR     WHITE
#define BG_COLOR     BLACK
#define FRAME_COLOR  DARKGREY


#define TASK_INTERVAL_MGUI (10L) 
#define TASK_ACTION_THRESHHOLD 25

#define SCREENSAVER_TIMEOUT ((10 * 60 * 1000L) / TASK_INTERVAL_MGUI) // 10 min

#ifdef LIB_ADAFRUIT_TFTLCD
extern Adafruit_TFTLCD tft;
#endif
#ifdef LIB_MCUFRIEND_KBV
extern MCUFRIEND_kbv tft;
#endif

extern TouchScreen ts;

class MGui : public Task
{
private:
    unsigned long screensaver_timeout = SCREENSAVER_TIMEOUT;
    unsigned int display_size_x;
    unsigned int display_size_y;
    unsigned int touch_pos_x;
    unsigned int touch_pos_y;
    unsigned int touch_size_x;
    unsigned int touch_size_y;
    unsigned int touch_max_x = (TS_MAX_X-TS_MIN_X)/8;
    unsigned int touch_max_y = (TS_MAX_Y-TS_MIN_Y)/8;
    TSPoint p;
    MScreen *screen = NULL;
    bool pressed = false;
    uint8_t threshhold = 0;
    
public:
    MGui():Task(TASK_INTERVAL_MGUI){};
    void setup();
    void run();
    void loop();
    void set_screen(MScreen *screen);
    void update(MScreen *screen);
};



#endif
