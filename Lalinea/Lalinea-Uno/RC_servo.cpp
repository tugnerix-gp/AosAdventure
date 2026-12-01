
#include "RC_servo.h"
#include "Moduls.h"


RCservo::RCservo()
:
port(servo_port)
{

}

void RCservo::setup()
{ 
    servo1.attach(servo1pin);  // attaches the servo on servopin1
    null_pos += appset.lfr.servo_corr;
} 



void RCservo::set_angle(int16_t angle)
{
    int16_t soll_pos = null_pos + angle;
    
    if (soll_pos < null_pos - max_angle )
    {
        soll_pos = null_pos - max_angle;
    }
    else if (soll_pos > null_pos + max_angle )
    {
        soll_pos = null_pos + max_angle;
    }
    
    if (soll_pos < current_pos - delta  )
    {
        current_pos -= delta;
    }
    else if (soll_pos > current_pos + delta  )
    {
        current_pos += delta;
    }
    else
    {
        current_pos = soll_pos;
    }
    
    servo1.write(current_pos);      // sets the servo position according to the scaled value
}

 
