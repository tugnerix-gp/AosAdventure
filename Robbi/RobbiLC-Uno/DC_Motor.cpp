
// Motor Driver: DRV 8833

/*
  xIN1 xIN2 xOUT1 xOUT2 FUNCTION
  0    0    Z     Z     Coast/fast decay
  0    1    L     H     Reverse
  1    0    H     L     Forward
  1    1    L     L     Brake/slow decay
*/

/*
The inputs can also be used for PWM control of the motor speed. When controlling a winding with PWM, when
the drive current is interrupted, the inductive nature of the motor requires that the current must continue to flow.
This is called recirculation current. To handle this recirculation current, the H-bridge can operate in two different
states: fast decay or slow decay. In fast decay mode, the H-bridge is disabled and recirculation current flows
through the body diodes; in slow decay, the motor winding is shorted.
*/

/*
To PWM using fast decay, the PWM signal is applied to one xIN pin while the other is held low; to use slow
decay, one xIN pin is held high.
*/

/*
  xIN1 xIN2 FUNCTION
  PWM  0    Forward PWM, fast decay 
  1    PWM  Forward PWM, slow decay
  0    PWM  Reverse PWM, fast decay
  PWM  1    Reverse PWM, slow decay
*/


// fast decay is used

//#define DEBUG

#include <Arduino.h>
#include "Application.h"
#include "DC_Motor.h"




#define DC_MOT_A1_PIN        MOTOR_A1_PIN  
#define DC_MOT_A2_PIN        MOTOR_A2_PIN 
#define DC_MOT_B1_PIN        MOTOR_B1_PIN
#define DC_MOT_B2_PIN        MOTOR_B2_PIN
//#define DC_MOT_SLEEP_PIN     MOTOR_SLEEP_PIN // allways HIGH

DC_Motor dc_motor;

void DC_Motor::setup()
{
    pinMode(DC_MOT_A1_PIN, OUTPUT);
    pinMode(DC_MOT_A2_PIN, OUTPUT);
    pinMode(DC_MOT_B1_PIN, OUTPUT);
    pinMode(DC_MOT_B2_PIN, OUTPUT);
    //pinMode(DC_MOT_SLEEP_PIN, OUTPUT);
    
    stop();
    //digitalWrite(DC_MOT_SLEEP_PIN, HIGH);  // enable driver
}

void DC_Motor::stop()
{
    digitalWrite(DC_MOT_A1_PIN, LOW);
    digitalWrite(DC_MOT_A2_PIN, LOW);
    digitalWrite(DC_MOT_B1_PIN, LOW);
    digitalWrite(DC_MOT_B2_PIN, LOW);
}

void DC_Motor::A_forward(uint8_t speed)
{
    digitalWrite(DC_MOT_A1_PIN, LOW);
    analogWrite(DC_MOT_A2_PIN, speed);
}

void DC_Motor::A_backward(uint8_t speed)
{
    digitalWrite(DC_MOT_A2_PIN, LOW);
    analogWrite(DC_MOT_A1_PIN, speed);
}

void DC_Motor::B_forward(uint8_t speed)
{
    digitalWrite(DC_MOT_B1_PIN, LOW);
    analogWrite(DC_MOT_B2_PIN, speed);
}

void DC_Motor::B_backward(uint8_t speed)
{
    digitalWrite(DC_MOT_B2_PIN, LOW);
    analogWrite(DC_MOT_B1_PIN, speed);
}

