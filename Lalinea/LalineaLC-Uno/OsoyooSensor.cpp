#define DEBUG

#include "Application.h"
#include "OsoyooSensor.h"

#define SENSOR_LINE_COUNT 5
#define SENSOR_VALUE_LINE_RANGE 2 //we need the half of it, so 1 will not work
#define SENSOR_POS_RANGE (SENSOR_LINE_COUNT * SENSOR_VALUE_LINE_RANGE) 

void OsoyooSensor::setup() {
    pinMode(LINE_SENSOR_0, INPUT);
    pinMode(LINE_SENSOR_1, INPUT);
    pinMode(LINE_SENSOR_2, INPUT);
    pinMode(LINE_SENSOR_3, INPUT);
    pinMode(LINE_SENSOR_4, INPUT);
}

enum LINE_POS_STATE OsoyooSensor::read(int16_t *pos) {
    uint8_t sensorValues[SENSOR_LINE_COUNT];
    uint8_t linesFound = 0;
    int16_t wheightSum = 0;
    int16_t position;
    sensorValues[0] = !digitalRead(LINE_SENSOR_0);
    sensorValues[1] = !digitalRead(LINE_SENSOR_1);
    sensorValues[2] = !digitalRead(LINE_SENSOR_2);
    sensorValues[3] = !digitalRead(LINE_SENSOR_3);
    sensorValues[4] = !digitalRead(LINE_SENSOR_4);

    for (uint8_t i = 0; i < SENSOR_LINE_COUNT; i++)
    {
        if (sensorValues[i]){
            linesFound++;
            wheightSum += (SENSOR_VALUE_LINE_RANGE/2 + i * SENSOR_VALUE_LINE_RANGE);
        }
    }
    if (linesFound == 0){
        *pos = 0;
        return LINE_POS_NO_LINE;
    }
    DEBUGP("lF = ");
    DEBUGP_VAR_LN(linesFound);
    DEBUGP("wS = ");
    DEBUGP_VAR_LN(wheightSum);
    // position in range from 0 to 4(SENSOR_POS_RANGE)
    position = wheightSum / linesFound;
    *pos = (position * LINE_POS_RANGE) / SENSOR_POS_RANGE - LINE_POS_RIGHT;
    return LINE_POS_VALID;
}
