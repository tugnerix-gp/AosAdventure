#ifndef PIXEL_STRIP_H_
#define PIXEL_STRIP_H_

#include "MaikAP-Rudolf.h"
#include <Arduino.h>
#if defined ADAFRUIT
#include <Adafruit_NeoPixel.h>
#elif defined FASTLED
#include <FastLED.h>
#include <FastLed_Nanit_Koval.h>
#endif
#include "Task.h"
#include "Snow.h"
#include "Worm.h"
#include "PixelSettings.h"

#if defined  ADAFRUIT
typedef Adafruit_NeoPixel NeoPixel_t;
#elif defined FASTLED
typedef FastLED_NeoPixel_Variant NeoPixel_t;
#endif

class PixelStrip : public Task, public PixelSettings
{
  private:
    Snow snow;
    Worm worm;
    int interval_counter;
    
    void run();

  public:
    int num_leds = 0;
    NeoPixel_t *pixels;
    
    PixelStrip();
    void setBrightness();
    void setup(NeoPixel_t *p, int num_leds);

    void rand();
    void colorWipe();

    void set_interval(long i);
    long get_interval();

    void set_step(uint8_t step);
    uint8_t get_step();

    void set_green(uint8_t color);
    uint8_t get_green();

    void set_red(uint8_t color);
    uint8_t get_red();

    void set_blue(uint8_t color);
    uint8_t get_blue();

    void set_anim(enum PIXEL_ANIM anim);
    enum PIXEL_ANIM get_anim();
};


#endif
