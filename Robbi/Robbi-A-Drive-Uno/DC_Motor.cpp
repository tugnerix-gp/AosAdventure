
// Motor Driver: TB 6612 FNG

//#define DEBUG

#include <Arduino.h>
#include "Application.h"
#include "DC_Motor.h"


#define DC_MOT_A_PWM_PIN     MOTOR_A_PWM_PIN
#define DC_MOT_A2_PIN        MOTOR_A2_PIN
#define DC_MOT_A1_PIN        MOTOR_A1_PIN
#define DC_MOT_B1_PIN        MOTOR_B1_PIN
#define DC_MOT_B2_PIN        MOTOR_B2_PIN
#define DC_MOT_B_PWM_PIN     MOTOR_B_PWM_PIN
//#define DC_MOT_SLEEP_PIN     MOTOR_SLEEP_PIN // allways HIGH

DC_Motor dc_motor;

void DC_Motor::setup()
{
    pinMode(DC_MOT_A_PWM_PIN, OUTPUT);
    pinMode(DC_MOT_A1_PIN, OUTPUT);
    pinMode(DC_MOT_A2_PIN, OUTPUT);
    pinMode(DC_MOT_B1_PIN, OUTPUT);
    pinMode(DC_MOT_B2_PIN, OUTPUT);
    pinMode(DC_MOT_B_PWM_PIN, OUTPUT);
    //pinMode(DC_MOT_SLEEP_PIN, OUTPUT);
    
    stop();
    //digitalWrite(DC_MOT_SLEEP_PIN, HIGH);  // enable driver
}

void DC_Motor::stop()
{
    digitalWrite(DC_MOT_A_PWM_PIN, LOW);
    digitalWrite(DC_MOT_A1_PIN, LOW);
    digitalWrite(DC_MOT_A2_PIN, LOW);
    digitalWrite(DC_MOT_B1_PIN, LOW);
    digitalWrite(DC_MOT_B2_PIN, LOW);
    digitalWrite(DC_MOT_B_PWM_PIN, LOW);
}

void DC_Motor::A_forward(uint8_t speed)
{
    digitalWrite(DC_MOT_A2_PIN, LOW);
    digitalWrite(DC_MOT_A1_PIN, HIGH);
    analogWrite(DC_MOT_A_PWM_PIN, speed);
}

void DC_Motor::A_backward(uint8_t speed)
{
    digitalWrite(DC_MOT_A1_PIN, LOW);
    digitalWrite(DC_MOT_A2_PIN, HIGH);
    analogWrite(DC_MOT_A_PWM_PIN, speed);
}

void DC_Motor::B_forward(uint8_t speed)
{
    digitalWrite(DC_MOT_B1_PIN, LOW);
    digitalWrite(DC_MOT_B2_PIN, HIGH);
    analogWrite(DC_MOT_B_PWM_PIN, speed);
}

void DC_Motor::B_backward(uint8_t speed)
{
    digitalWrite(DC_MOT_B2_PIN, LOW);
    digitalWrite(DC_MOT_B1_PIN, HIGH);
    analogWrite(DC_MOT_B_PWM_PIN, speed);
}

