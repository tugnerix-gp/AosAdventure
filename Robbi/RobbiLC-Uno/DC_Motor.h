#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include "Arduino.h"

class DC_Motor
{
private:
public:
    void setup();
    void stop();
    void A_forward(uint8_t speed);
    void A_backward(uint8_t speed);
    void B_forward(uint8_t speed);
    void B_backward(uint8_t speed);
};


extern DC_Motor dc_motor;

#endif
