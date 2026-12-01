#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_


#include "Grove.h"


class DC_Motor
{
private:
public:
    void setup();
    void stop();
    void forward(uint8_t speed);
    void backward(uint8_t speed);
};




#endif
