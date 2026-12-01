

#ifndef MAKEBLOCKSENSOR_H_
#define MAKEBLOCKSENSOR_H_

#include <MeLineFollower.h>
#include "LineSensorInterface.h"


class MakeblockSensor : public LineSensorInterface
{
private:
    /* LineFinder module (blue) can ONLY be connected to port 3, 4, 6, of base shield. */

    MeLineFollower lineFinder;
    
public:
    MakeblockSensor();
    enum LINE_POS_STATE read(int16_t *pos);
};



#endif //MAKEBLOCKSENSOR_H_
