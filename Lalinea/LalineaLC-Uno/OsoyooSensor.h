#ifndef OSOYOO_SENSOR_H_
#define OSOYOO_SENSOR_H_

#include "LineSensorInterface.h"


class OsoyooSensor : public LineSensorInterface
{
private:
public:
    void setup();
    enum LINE_POS_STATE read(int16_t *pos);
};

#endif
