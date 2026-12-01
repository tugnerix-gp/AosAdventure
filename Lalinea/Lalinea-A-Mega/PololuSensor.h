#ifndef POLOLUSENSOR_H_
#define POLOLUSENSOR_H_

// This example is designed for use with six analog QTR sensors. These
// reflectance sensors should be connected to analog pins A0 to A5. The
// sensors' emitter control pin (CTRL or LEDON) can optionally be connected to
// digital pin 2, or you can leave it disconnected and remove the call to
// setEmitterPin().
//
// The main loop of the example reads the raw sensor values (uncalibrated). You
// can test this by taping a piece of 3/4" black electrical tape to a piece of
// white paper and sliding the sensor across it. It prints the sensor values to
// the serial monitor as numbers from 0 (maximum reflectance) to 1023 (minimum
// reflectance).


#include <QTRSensors.h>
#include "LineSensorInterface.h"



#define SENSOR_LINE_COUNT 6

class PololuSensor : public LineSensorInterface
{
private:
    QTRSensors qtr;
    uint16_t sensorValues[SENSOR_LINE_COUNT];
    
public:
    void setup();
    enum LINE_POS_STATE read(int16_t *pos);
};



#endif //POLOLUSENSOR_H_
