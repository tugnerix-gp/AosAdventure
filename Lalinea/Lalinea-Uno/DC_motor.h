
#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include <MeDCMotor.h>
#include "Lalinea-Uno.h"

class DC_motor
{

private:
    MeDCMotor motorR;
    MeDCMotor motorL;


public:
    
    DC_motor();
    void stop();
    void drive(int16_t speed_left, int16_t speed_right);
};


#endif // DC_MOTOR_H_
