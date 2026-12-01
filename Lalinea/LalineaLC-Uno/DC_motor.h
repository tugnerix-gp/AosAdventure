
#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include "Application.h"

#define MAX_SPEED   255 
#define FAST_SPEED  150
#define SLOW_SPEED  100

class DC_motor
{

private:
    void r_advance(uint8_t speed);  //Forward
    void r_back(uint8_t speed);  //Reverse
    void l_advance(uint8_t speed);  //Forward
    void l_back(uint8_t speed);  //Reverse

public:
    void setup();
    void stop();
    void drive(int16_t speed_left, int16_t speed_right);
};


#endif // DC_MOTOR_H_
