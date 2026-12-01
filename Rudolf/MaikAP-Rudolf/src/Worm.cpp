/*
 * Stars.cpp
 *
 *  Created on: 21.11.2022
 *      Author: maik
 */

#include "PixelStrip.h"
#include "Worm.h"

// Theater-marquee-style chasing lights. Pass in a color (32-bit value,
// a la strip.Color(r,g,b) as mentioned above), and a delay time (in ms)
// between frames.
void
Worm::theaterChase(PixelStrip * p, uint32_t color)
{
    p->pixels->clear(); 
    // 'c' counts up from 'b' to end of strip in steps of 3...
    for (int c = b; c < p->num_leds; c += 3) {
        p->pixels->setPixelColor(c, color);
    }
    if (++b >= 3) b = 0;
}



// Rainbow cycle along whole strip. Pass delay time (in ms) between frames.
void Worm::rainbow(PixelStrip * p, uint8_t step)
{
    p->pixels->clear();
    for (int i = 0; i < p->num_leds; i++) {
        // hue of pixel 'c' is offset by an amount to make one full
        // revolution of the color wheel (range 65536) along the length
        // of the strip (strip.numPixels() steps):
        int hue = firstPixelHue + i * 255 / p->num_leds;
        uint32_t color = p->pixels->gamma32(p->pixels->ColorHSV(hue*255)); // hue -> RGB
        p->pixels->setPixelColor(i, color);
    }
    firstPixelHue += step;
}



// Rainbow-enhanced theater marquee. Pass delay time (in ms) between frames.
void Worm::theaterChaseRainbow(PixelStrip * p, uint8_t step)
{
    p->pixels->clear();
    // 'c' counts up from 'b' to end of strip in increments of 3...
    for (int c = b; c < p->num_leds; c += 3) {
        // hue of pixel 'c' is offset by an amount to make one full
        // revolution of the color wheel (range 65536) along the length
        // of the strip (strip.numPixels() steps):
        int hue = firstPixelHue + c * 255 / p->num_leds;
        uint32_t color = p->pixels->gamma32(p->pixels->ColorHSV(hue*255)); // hue -> RGB
        p->pixels->setPixelColor(c, color);
    }
    firstPixelHue += step;  // One cycle of color wheel over 90 frames
    if (++b >= 3) b = 0;
}
