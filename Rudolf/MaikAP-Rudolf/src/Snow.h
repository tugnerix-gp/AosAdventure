/*
 * Stars.h
 *
 *  Created on: 21.11.2022
 *      Author: maik
 */

#ifndef SNOW_H_
#define SNOW_H_

#include <Arduino.h>

class PixelStrip;

class Snow {
  private:
    void step(PixelStrip *p, uint8_t red, uint8_t green, uint8_t blue);

  public:
    void snow(PixelStrip *p);
    void stars(PixelStrip *p, uint8_t on_mask, uint8_t off_mask);
};


#endif                          /* SNOW_H_ */
