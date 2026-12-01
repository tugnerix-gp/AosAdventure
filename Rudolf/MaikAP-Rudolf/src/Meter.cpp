/*
 * Meter.cpp
 *
 *  Created on: 21.11.2022
 *      Author: maik
 */

#include "Meter.h"
#include "PixelStrip.h"

#ifdef USE_PIXEL

#define FULL_COLOR 127
#define HALF_COLOR 63

void  Meter::setup(PixelStrip *s)
{
    strip = s;
}

void
 Meter::prozent(int value)
{
    strip->set_anim(PIXEL_ANIM_METER);

    if (value < 0)
        value = 0;
    if (value > 100)
        value = 100;
    this->value = value;
    int pixel_val = (strip->num_leds * value + 50) / 100;
    int i;
    uint32_t color = strip->pixels->Color(
        strip->on_mask & RUDOLF_MASK_RED ? FULL_COLOR : 0,
        strip->on_mask & RUDOLF_MASK_GREEN ? FULL_COLOR : 0,
        strip->on_mask & RUDOLF_MASK_BLUE ? FULL_COLOR : 0);
    uint32_t bg_color = strip->pixels->Color(
        strip->off_mask & RUDOLF_MASK_RED ? FULL_COLOR : 0,
        strip->off_mask & RUDOLF_MASK_GREEN ? FULL_COLOR : 0,
        strip->off_mask & RUDOLF_MASK_BLUE ? FULL_COLOR : 0);
    strip->pixels->clear();
    for (i = 0; i < strip->num_leds; ++i) {
        if (i < pixel_val)
            strip->pixels->setPixelColor(i, color);
        else
            strip->pixels->setPixelColor(i, bg_color);
    }
}


void Meter::temperatur(int value)
{
    strip->set_anim(PIXEL_ANIM_METER);

    if (value < -30)
        value = -30;
    if (value > 59)
        value = 59;
    this->value = value;
    strip->pixels->clear();
    int zero_pixel = 30;
    strip->pixels->setPixelColor(zero_pixel, strip->pixels->Color(FULL_COLOR, 0, 0)); // Red
    if (value < 0) {
        for (int i = -1; i >= value; --i) {
            if (i >= -10) {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(0, FULL_COLOR,FULL_COLOR));
            } else if (i >= -20) {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(0, HALF_COLOR,FULL_COLOR));
            } else {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(0, 0,FULL_COLOR));
            }
        }
    } else if (value > 0) {
        for (int i = 1; i <= value; ++i) {
            if (i <= 10) {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(0, FULL_COLOR,HALF_COLOR));
            } else if (i <= 20) {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(0, FULL_COLOR,0));
            } else if (i <= 30) {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(HALF_COLOR, FULL_COLOR,0));
            } else if (i <= 40) {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(FULL_COLOR,FULL_COLOR,0));
            } else if (i <= 50) {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(FULL_COLOR,HALF_COLOR,0));
            } else {
                strip->pixels->setPixelColor(i + zero_pixel, strip->pixels->Color(FULL_COLOR,0,0));
            }
        }
    }
}

#endif
