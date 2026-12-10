#include "Modules.h"


void RCservo::setup()
{ 
  servo1.attach(SERVO_1_PIN);  // attaches the servo on servopin1
  //null_pos += settings.servo_pos_corr;
} 



void RCservo::set(unsigned int val)
{
    current_pos = val;     
    servo1.write(current_pos);
}

 
