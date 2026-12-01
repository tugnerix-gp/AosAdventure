/*
 * Stars.h
 *
 *  Created on: 21.11.2022
 *      Author: maik
 */

#ifndef WORM_H_
#define WORM_H_

#include <Arduino.h>


class PixelStrip;

class Worm {
  private:

    uint8_t firstPixelHue = 0; // rotating "base color" used by many of the patterns
    int b = 0;

  public:

    void theaterChase(PixelStrip * p, uint32_t color);
    void rainbow(PixelStrip * p, uint8_t step);
    void theaterChaseRainbow(PixelStrip * p, uint8_t step);

};


#endif                          /* WORM_H_ */
