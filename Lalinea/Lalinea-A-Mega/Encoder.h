#ifndef ENCODER_H_
#define ENCODER_H_

#include <MePort.h>
#include <Task.h>
#include "Lalinea.h"

class Encoder : public Task
{
private:
    MePort port;
    int16_t sensor1pin = port.pin1(); //SLOT1
    int16_t sensor2pin = port.pin2(); //SLOT2

    void run();

public:
    Encoder();
    void setup();
    long get_counter_1();
    long get_counter_2();
    void set_dir(bool direction);
        
};

#endif
