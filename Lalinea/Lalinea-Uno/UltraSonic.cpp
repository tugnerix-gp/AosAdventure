//#define DEBUG

#include "Lalinea-Uno.h"
#include "Moduls.h"

UltraSonic::UltraSonic()
:
    Task(TASK_INTERVAL_SONIC),
    ultra_sonic(ultra_sonic_port)
{
}

void UltraSonic::setup()
{
    servo.setup();
}

double UltraSonic::get_distance()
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
        distance = ultra_sonic.distanceCm();
        servo.set_angle(angle);
    }
}

