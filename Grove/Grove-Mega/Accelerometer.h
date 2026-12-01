/*
 * Accelerometer.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef ACCELEROMETER_H_
#define ACCELEROMETER_H_

#include <Task.h>
#include <ADXL345.h>
#include "Grove.h"


class Accelerometer : public Task
{
  private:
    ADXL345 adxl; //variable adxl is an instance of the ADXL345 library
    
    void run ();
  public:
    int x,y,z;
    double ax,ay,az;

    Accelerometer():Task(TASK_INTERVAL_ACCELEROMETER){};
    void setup();
    void read();

};



#endif                          /* ACCELEROMETER_H_ */
