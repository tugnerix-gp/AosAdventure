
#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include <Task.h>
#include "RC_servo.h"

class UltraSonic : public Task
{
private:
    RCservo servo;
    float distance = 0;
    int16_t angle = 0;
    bool running = false;

    void run();

public:
    UltraSonic();
    void setup();
    void start();
    void stop();
    float get_distance();
    void set_angle(int16_t angle);

};


#endif // ULTRASONIC_H_
