#ifndef MOS_STEPPER_H_
#define MOS_STEPPER_H_

#include "Grove.h"


class MOS_Stepper
{
private:
    bool run_stepper = false;
    long position[1]; // An array to store the target positions for each stepper motor
public:
    void setup();
    void loop();

    void move(int pos);
};

#endif
