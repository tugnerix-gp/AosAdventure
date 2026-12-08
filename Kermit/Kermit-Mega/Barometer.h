/*
 * Barometer.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef BAROMETER_H_
#define BAROMETER_H_

#include <Task.h>
#include <Adafruit_BMP085.h>
#include "Kermit.h"

class Barometer : public Task
{
  private:
    float temperature;
    float pressure;
    float altitude;
    Adafruit_BMP085 myBarometer;

    void run();
  public:
    Barometer():Task(TASK_INTERVAL_BAROMETER){};
    void setup();
    float get_temperature();
    float get_pressure();
    float get_pressure_hPa();
    float get_atmosphere();
    float get_altitude();

};



#endif                          /* BAROMETER_H_ */
