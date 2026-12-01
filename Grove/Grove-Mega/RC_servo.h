
#ifndef RC_SERVO_H_
#define RC_SERVO_H_

#include "Grove.h"
#include "Servo.h"

class RCservo
{
private:
    /* Die Versorgungsspannung fuer RC Servos ist typabhängig(BEC) und darf nicht zu hoch sein.
     * Für Standard Servos sind 5V vorgesehen und es wird daher
     * ein eigener Fixspannungsregler mit 5V verwendet.
     */
    
    /* Maximaler Ausschlag =  null_pos - max_angle   bis null_pos + max_angle.
     */
    const int8_t max_angle = 60;
    
    /* Bereich geht von 0 - 180 Grad.
     * 90 Grad ist die Nullposition für gerade aus fahren.
     */
    uint8_t null_pos = 90;
    uint8_t current_pos = null_pos;

    Servo servo1;  // create servo object to control a servo
    
public:

    void setup();
    void set(unsigned int val);

};


#endif // RC_SERVO_H_
