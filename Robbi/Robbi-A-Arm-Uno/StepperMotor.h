#ifndef STEPPER_MOTOR_H_
#define STEPPER_MOTOR_H_

#include "Arduino.h"

class StepperMotor
{
private:
    long position[3]; // An array to store the target positions for each stepper motor

public:
    void setup();
    void pos(int x, int y, int z);
};

extern StepperMotor stepper_motor;

#endif
