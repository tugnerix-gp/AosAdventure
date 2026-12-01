//#define DEBUG

#include "Application.h"
#include "Moduls.h"


UltraSonic::UltraSonic()
:
    Task(TASK_INTERVAL_SONIC)
{
}

void UltraSonic::setup()
{
    pinMode(ULTRA_SONIC_TRIG_PIN, OUTPUT);
    pinMode(ULTRA_SONIC_ECHO_PIN, INPUT);
    servo.setup();
}

float UltraSonic::get_distance()
{
    return distance;
}

void UltraSonic::set_angle(int16_t angle)
{
    if (angle > SERVO_MAX_ANGLE) angle = SERVO_MAX_ANGLE;
    if (angle < -SERVO_MAX_ANGLE) angle = -SERVO_MAX_ANGLE;
    this->angle = angle;
}

void UltraSonic::start()
{
    running = true;
}

void UltraSonic::stop()
{
    running = false;
}

void UltraSonic::run()
{
    if (running){
        float duration;
        
        digitalWrite(ULTRA_SONIC_TRIG_PIN, LOW); 
        delayMicroseconds(2);
        
        digitalWrite(ULTRA_SONIC_TRIG_PIN, HIGH);
        delayMicroseconds(10);
        digitalWrite(ULTRA_SONIC_TRIG_PIN, LOW);
        
        duration = pulseIn(ULTRA_SONIC_ECHO_PIN, HIGH);
        distance = (duration / 2) * 0.0344;
        
        if (distance >= 400) distance = 400;
        else if (distance <= 2) distance = 2;
        
        DEBUGP("Distance = ");
        DEBUGP_VAR(distance);
        DEBUGP_LN(" cm");
    
        servo.set_angle(angle);
    }
}
