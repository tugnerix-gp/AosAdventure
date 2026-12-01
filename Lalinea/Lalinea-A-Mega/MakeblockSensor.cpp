
#include "Moduls.h"

MakeblockSensor::MakeblockSensor()
:
lineFinder(line_sensor_port)
{

}

enum LINE_POS_STATE MakeblockSensor::read(int16_t *pos)
{
    int sensorState = lineFinder.readSensors();
        
    switch(sensorState)
    {
    case S1_IN_S2_IN:
    {
        *pos = LINE_POS_CENTER;
    }
    case S1_IN_S2_OUT:
    {
        *pos = LINE_POS_LEFT;
        break;
    }
    case S1_OUT_S2_IN:
    {
        *pos = LINE_POS_RIGHT;
        break;
    }
    case S1_OUT_S2_OUT:
    {
        *pos = LINE_POS_CENTER;
        return LINE_POS_NO_LINE; 
    }
    default:
    {
        break;
    }
    }
    return LINE_POS_VALID;
}
