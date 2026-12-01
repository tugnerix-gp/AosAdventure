#include "Modules.h"


void RCservo::setup()
{ 
  servo1.attach(SERVO_1_PIN);  // attaches the servo on servopin1
  //null_pos += settings.servo_pos_corr;
} 



void RCservo::set(unsigned int val)
{
    current_pos = map(val, 0, 1023, 0, 180);     // scale it for use with the servo (value between 0 and 180)
    servo1.write(current_pos);      // sets the servo position according to the scaled value
}

 
