/*Declare L298N Dual H-Bridge Motor Controller directly since there is not a library to load.*/

#include "DC_motor.h"


void DC_motor::stop()
{
    analogWrite(RightMotorSpeedPin, 0);
    analogWrite(LeftMotorSpeedPin, 0);
    digitalWrite(RightMotorDirPin1, LOW);
    digitalWrite(RightMotorDirPin2, LOW);
    digitalWrite(LeftMotorDirPin1, LOW);
    digitalWrite(LeftMotorDirPin2, LOW);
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
    if (speed_left >= 0){
        l_advance(speed_left);
    }
    else {
        l_back(-speed_left);
    }
    if (speed_right >= 0){
        r_advance(speed_right);
    }
    else{
        r_back(-speed_right);
    }
}


/*motor control*/
void DC_motor::r_advance(uint8_t speed)  //Forward
{
    digitalWrite(RightMotorDirPin1, HIGH);
    digitalWrite(RightMotorDirPin2, LOW);
    analogWrite(RightMotorSpeedPin, speed);
}

void DC_motor::r_back(uint8_t speed)  //Reverse
{
    digitalWrite(RightMotorDirPin1, LOW);
    digitalWrite(RightMotorDirPin2, HIGH);
    analogWrite(RightMotorSpeedPin, speed);
}

void DC_motor::l_advance(uint8_t speed)  //Forward
{
    digitalWrite(LeftMotorDirPin1, HIGH);
    digitalWrite(LeftMotorDirPin2, LOW);
    analogWrite(LeftMotorSpeedPin, speed);
}

void DC_motor::l_back(uint8_t speed)  //Reverse
{
    digitalWrite(LeftMotorDirPin1, LOW);
    digitalWrite(LeftMotorDirPin2, HIGH);
    analogWrite(LeftMotorSpeedPin, speed);
}


void DC_motor::setup()
{
    pinMode(RightMotorDirPin1, OUTPUT); 
    pinMode(RightMotorDirPin2, OUTPUT); 
    pinMode(RightMotorSpeedPin, OUTPUT);  
 
    pinMode(LeftMotorDirPin1, OUTPUT);
    pinMode(LeftMotorDirPin2, OUTPUT); 
    pinMode(LeftMotorSpeedPin, OUTPUT); 

    stop();     //stop move  
}
