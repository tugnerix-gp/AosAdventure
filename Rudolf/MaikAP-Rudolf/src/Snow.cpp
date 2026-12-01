/*
 * Stars.cpp
 *
 *  Created on: 21.11.2022
 *      Author: maik
 */

#include "MaikAP-Rudolf.h"
#include "PixelStrip.h"
#include "Snow.h"

void
Snow::snow(PixelStrip *p)
{
    uint8_t white;
    white = random(RUDOLF_COLOR_SIZE);
    step(p, white, white, white);
}

void Snow::stars(PixelStrip *p, uint8_t on_mask, uint8_t off_mask)
{
    uint8_t green;
    uint8_t red;
    uint8_t blue;
    if (on_mask & RUDOLF_MASK_GREEN) {
        green = RUDOLF_COLOR_MAX;
    } else if (off_mask & RUDOLF_MASK_GREEN) {
        green = 0;
    } else {
        green = random(RUDOLF_COLOR_SIZE);
    }
    if (on_mask & RUDOLF_MASK_RED) {
        red = RUDOLF_COLOR_MAX;
    } else if (off_mask & RUDOLF_MASK_RED) {
        red = 0;
    } else {
        red = random(RUDOLF_COLOR_SIZE);
    }
    if (on_mask & RUDOLF_MASK_BLUE) {
        blue = RUDOLF_COLOR_MAX;
    } else if (off_mask & RUDOLF_MASK_BLUE) {
        blue = 0;
    } else {
        blue = random(RUDOLF_COLOR_SIZE);
    }
    step(p, red, green, blue);
}

void Snow::step(PixelStrip *p, uint8_t red, uint8_t green, uint8_t blue)
{
    int i, n = p->num_leds / 10;
    for (i = 0; i < n; ++i) {
        p->pixels->setPixelColor(random(p->num_leds),
                                 p->pixels->Color(red, green, blue));
        p->pixels->setPixelColor(random(p->num_leds),
                                 p->pixels->Color(0, 0, 0)); // Black
        p->pixels->setPixelColor(random(p->num_leds),
                                 p->pixels->Color(0, 0, 0));
        p->pixels->setPixelColor(random(p->num_leds),
                                 p->pixels->Color(0, 0, 0));
    }
}
