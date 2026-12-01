#define DEBUG

#include "Lalinea.h"
#include "PololuSensor.h"

#define SENSOR_VALUE_RANGE_MAX    1023   // analog read range is from 0 to 1023
#define SENSOR_VALUE_LINE_MIN     200    // values below 150 indicate no line
#define SENSOR_VALUE_LINE_MAX     700    // represents the value we read maximum vor a line
#define SENSOR_VALUE_LINE_RANGE   (SENSOR_VALUE_LINE_MAX - SENSOR_VALUE_LINE_MIN)
#define SENSOR_POS_RANGE (SENSOR_LINE_COUNT * SENSOR_VALUE_LINE_RANGE) 

void PololuSensor::setup()
{
    qtr.setTypeAnalog();
    qtr.setSensorPins((const uint8_t[]){
            POLOLU_SENSOR_LINE_1,
            POLOLU_SENSOR_LINE_2,
            POLOLU_SENSOR_LINE_3,
            POLOLU_SENSOR_LINE_4,
            POLOLU_SENSOR_LINE_5,
            POLOLU_SENSOR_LINE_6
        }, SENSOR_LINE_COUNT);
    qtr.setEmitterPin(POLOLU_SENSOR_CTRL);
}

enum LINE_POS_STATE PololuSensor::read(int16_t *pos)
{
    // read the sensor values as numbers from 0 to 1023, where 0 means maximum
    // reflectance and 1023 means minimum reflectance
    int linesFound = 0;
    int32_t wheightSum = 0;
    int32_t position;
    qtr.read(sensorValues);
    for (uint8_t i = 0; i < SENSOR_LINE_COUNT; i++)
    {
        DEBUGP_VAR(sensorValues[i]);
        DEBUGP(", ");
        int16_t val = sensorValues[i] - SENSOR_VALUE_LINE_MIN;
        if (val > 0){
            linesFound += 1;
            if (val > SENSOR_VALUE_LINE_RANGE)
                val = SENSOR_VALUE_LINE_RANGE;
            wheightSum += (val + i * SENSOR_VALUE_LINE_RANGE);
        }
    }
    DEBUGP("\n");
    if (linesFound == 0){
        *pos = LINE_POS_CENTER;
        return LINE_POS_NO_LINE;
    }
    // position in range from 0 to 4200(SENSOR_POS_RANGE)
    position = wheightSum / linesFound;
    *pos = (position * LINE_POS_RANGE) / SENSOR_POS_RANGE - LINE_POS_RANGE / 2;
    return LINE_POS_VALID;
}
