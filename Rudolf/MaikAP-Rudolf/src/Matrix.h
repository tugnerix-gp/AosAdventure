#ifndef MATRIX_H_
#define MATRIX_H_

#include "MaikAP-Rudolf.h"
#include <Arduino.h>
#include <Callback.h>
#include <Adafruit_GFX.h>
#if defined ADAFRUIT
#include <Adafruit_NeoMatrix.h>
#include <Adafruit_NeoPixel.h>
#elif defined FASTLED
#include <FastLED_NeoMatrix.h>
#include <FastLED.h>
#endif
#include "MatrixSettings.h"



#if defined  ADAFRUIT
typedef Adafruit_NeoMatrix NeoMatrix_t;
#elif defined FASTLED
typedef FastLED_NeoMatrix NeoMatrix_t;
#endif

// This could also be defined as matrix->color(255,0,0) but those defines
// are meant to work for adafruit_gfx backends that are lacking color()
#define LED_BLACK		0

#define LED_RED_VERYLOW 	(3 <<  11)
#define LED_RED_LOW 		(7 <<  11)
#define LED_RED_MEDIUM 		(15 << 11)
#define LED_RED_HIGH 		(31 << 11)

#define LED_GREEN_VERYLOW	(1 <<  5)
#define LED_GREEN_LOW 		(15 << 5)
#define LED_GREEN_MEDIUM 	(31 << 5)
#define LED_GREEN_HIGH 		(63 << 5)

#define LED_BLUE_VERYLOW	3
#define LED_BLUE_LOW 		7
#define LED_BLUE_MEDIUM 	15
#define LED_BLUE_HIGH 		31

#define LED_ORANGE_VERYLOW	(LED_RED_VERYLOW + LED_GREEN_VERYLOW)
#define LED_ORANGE_LOW		(LED_RED_LOW     + LED_GREEN_LOW)
#define LED_ORANGE_MEDIUM	(LED_RED_MEDIUM  + LED_GREEN_MEDIUM)
#define LED_ORANGE_HIGH		(LED_RED_HIGH    + LED_GREEN_HIGH)

#define LED_PURPLE_VERYLOW	(LED_RED_VERYLOW + LED_BLUE_VERYLOW)
#define LED_PURPLE_LOW		(LED_RED_LOW     + LED_BLUE_LOW)
#define LED_PURPLE_MEDIUM	(LED_RED_MEDIUM  + LED_BLUE_MEDIUM)
#define LED_PURPLE_HIGH		(LED_RED_HIGH    + LED_BLUE_HIGH)

#define LED_CYAN_VERYLOW	(LED_GREEN_VERYLOW + LED_BLUE_VERYLOW)
#define LED_CYAN_LOW		(LED_GREEN_LOW     + LED_BLUE_LOW)
#define LED_CYAN_MEDIUM		(LED_GREEN_MEDIUM  + LED_BLUE_MEDIUM)
#define LED_CYAN_HIGH		(LED_GREEN_HIGH    + LED_BLUE_HIGH)

#define LED_WHITE_VERYLOW	(LED_RED_VERYLOW + LED_GREEN_VERYLOW + LED_BLUE_VERYLOW)
#define LED_WHITE_LOW		(LED_RED_LOW     + LED_GREEN_LOW     + LED_BLUE_LOW)
#define LED_WHITE_MEDIUM	(LED_RED_MEDIUM  + LED_GREEN_MEDIUM  + LED_BLUE_MEDIUM)
#define LED_WHITE_HIGH		(LED_RED_HIGH    + LED_GREEN_HIGH    + LED_BLUE_HIGH)

#define MATRIX_TEXT_SIZE 32


#ifdef USE_MATRIX

extern Signal<int> matrixIdleState;



enum MATRIX_STATE {
    MATRIX_STATE_IDLE_INIT,
    MATRIX_STATE_IDLE,
    MATRIX_STATE_GRAFIK_INIT,
    MATRIX_STATE_GRAFIK,
    MATRIX_STATE_TEXT_INIT,
    MATRIX_STATE_TEXT,
    MATRIX_STATE_SMILEY_INIT,
    MATRIX_STATE_SMILEY,
    MATRIX_STATE_ANIM_INIT,
    MATRIX_STATE_ANIM,
};

class Matrix : public MatrixSettings
{
  private:

    enum MATRIX_STATE state = MATRIX_STATE_IDLE_INIT;

    unsigned long previousMillis = 0;
    unsigned long interval;
    unsigned long tmp_interval;

    unsigned long previousMillisGrafik = 0;
    unsigned long intervalGrafik = 10000;

    NeoMatrix_t *matrix;
    uint8_t mw, mh;
    
    int x, l;
    char text[MATRIX_TEXT_SIZE] = { 0 };
    char msg[MATRIX_MSG_COUNT][MATRIX_TEXT_SIZE] = { { 0 } };
    const unsigned short *bitmap24 = nullptr;
    const unsigned short *bitmap14 = nullptr;

    bool show_text();
    void set_text(String str);
    void set_text_color();

    void fixdrawRGBBitmap(int16_t x, int16_t y, const uint16_t * bitmap, int16_t w, int16_t h);
    void display_four_white();
    bool display_bitmap(uint8_t bmp_num, uint16_t color);
    bool display_rgbBitmap();
    void display_panOrBounceBitmap(uint8_t bitmapSize);
    void display_time();

    uint8_t msg_id = 0;
    uint8_t local_msg_id = 0;
    uint8_t big_emoji_id = 0;
    uint8_t small_emoji_id = 0;
    uint8_t one_color_emoji_id = 0;


  public:

    Matrix(NeoMatrix_t *m, uint8_t w, uint8_t h);
    void setBrightness();
    void setup();
    void loop();

    void set_interval(long interval);
    long get_interval();

    void set_msg(String str);
    void set_msg(String str, uint8_t id);
    String get_msg();

    void set_msg_id(uint8_t id);
    uint8_t get_msg_id();


    void set_green(uint8_t green);
    void set_red(uint8_t red);
    void set_blue(uint8_t blue);

    uint8_t get_green();
    uint8_t get_red();
    uint8_t get_blue();

    void set_bg_green(uint8_t green);
    void set_bg_red(uint8_t red);
    void set_bg_blue(uint8_t blue);

    uint8_t get_bg_green();
    uint8_t get_bg_red();
    uint8_t get_bg_blue();

    uint8_t get_big_emoji_id();
    uint8_t get_small_emoji_id();
    uint8_t get_one_color_emoji_id();

    void set_big_emoji_id(uint8_t id);
    void set_small_emoji_id(uint8_t id);
    void set_one_color_emoji_id(uint8_t id);
};

#endif

#endif
