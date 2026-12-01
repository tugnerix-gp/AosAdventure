
#include "DC_motor.h"

#define MAX_SPEED 255

DC_motor::DC_motor()
:
    motorL(M2),
    motorR(M1)
{

}

void DC_motor::stop()
{
    motorL.stop();
    motorR.stop();
}

/* motor speed values: between -255 and 255. */

/* Use interface with left and right speed instead of speed and turn
 * as it is more flexible.
 */
void DC_motor::drive(int16_t speed_left, int16_t speed_right)
{
    if (speed_left > MAX_SPEED) speed_left = MAX_SPEED;
    else if (speed_left < -MAX_SPEED) speed_left = -MAX_SPEED;
    if (speed_right > MAX_SPEED) speed_right = MAX_SPEED;
    else if (speed_right < -MAX_SPEED) speed_right = -MAX_SPEED;
    motorL.run(speed_left);
    motorR.run(speed_right);
}
