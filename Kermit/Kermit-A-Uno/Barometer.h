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
#include "Kermit-Sensor.h"

class Barometer : public Task
{
  private:
    float temperature;
    float pressure;
    Adafruit_BMP085 myBarometer;

    void run();
  public:
    Barometer():Task(TASK_INTERVAL_BAROMETER){}; // read sensor values all 2 seconds
    void setup();
    float get_temperature();
    float get_pressure();

};



#endif                          /* BAROMETER_H_ */
