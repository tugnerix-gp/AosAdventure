/*
 * Stars.h
 *
 *  Created on: 21.11.2022
 *      Author: maik
 */

#ifndef METER_H_
#define METER_H_

#include <Arduino.h>
#include "MaikAP-Rudolf.h"
#include "PixelStrip.h"

class Meter {
  private:
    PixelStrip *strip;
    
  public:
    int value = 0;
    void setup(PixelStrip *s);
    void prozent(int value);
    void temperatur(int value);

};


#endif                          /* METER_H_ */
