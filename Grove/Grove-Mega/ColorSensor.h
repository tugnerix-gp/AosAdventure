/*
 * ColorSensor.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef COLORSENSOR_H_
#define COLORSENSOR_H_

#include <GroveColorSensor.h>
#include "Grove.h"


class ColorSensor
{
  private:

  public:
    int red, green, blue;
    void setup();
    void read();

};



#endif                          /* COLORSENSOR_H_ */
