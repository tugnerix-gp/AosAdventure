
#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include <MeUltrasonicSensor.h>
#include <Task.h>
#include "RC_servo.h"

class UltraSonic : public Task
{
private:
    /* Ultrasonic module (yellow) can ONLY be connected to port 3, 4, 6, 7, 8 of base shield. */
    MeUltrasonicSensor ultra_sonic;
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
    double get_distance();
    void set_angle(int16_t angle);

};


#endif // ULTRASONIC_H_
