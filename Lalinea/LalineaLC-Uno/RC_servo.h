
#ifndef RC_SERVO_H_
#define RC_SERVO_H_

#include <Servo.h>
#include "Application.h"

#define SERVO_MAX_ANGLE 60

class RCservo
{
private:
    /* Der Servo wird vom Ultra Sonic Sensor angesteuert
     * weil er sich nicht bewegen darf wenn die Distanz gemessen wird. */
    
    /* Maximaler Ausschlag =  null_pos - max_angle   bis null_pos + max_angle. */
    const int8_t max_angle = SERVO_MAX_ANGLE;       
    const int8_t delta = 10;          /* Increment bei einem Aufruf */
    
    /* Bereich geht von 0 - 180 Grad.  90 Grad ist die Nullposition für gerade aus fahren. */
    int16_t null_pos = 90;
    int16_t current_pos = null_pos;
    
    Servo servo1;
    
    int16_t servo1pin = RC_SERVO_PIN;
    
    
public:
    void setup();
    void set_angle(int16_t angle);
};


#endif // RC_SERVO_H_
