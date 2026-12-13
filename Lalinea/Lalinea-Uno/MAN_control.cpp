
#include "MAN_control.h"
#include "Moduls.h"

void MAN_control::calc_speed(int16_t base)
{
    if (speed < base) speed += 5;
    if (speed > base) speed -= 5; 
}

void MAN_control::calc_turn(int16_t base)
{
    if (turn < base) turn += 5;
    if (turn > base) turn -= 5; 
}

void MAN_control::run()
{
    if (running){
        if (sonic.get_distance() < 20){
            dc_motor.stop();
        } else {
            calc_speed(speed_base);
            calc_turn(turn_base);
            dc_motor.drive(speed + turn, speed - turn);
            sonic.set_angle(-turn/2);
        }
    }
}

void MAN_control::start()
{
    sonic.start();
    running = true;
}

void MAN_control::stop()
{
    sonic.stop();
    dc_motor.stop();
    running = false;
}

void MAN_control::control(enum M_STATE state)
{
    switch(state)
    {
    case(M_STOP):
    {
        speed_base = 0;
        turn_base = 0;
        break;  
    }
    case(M_FORWARD):
    {
        speed_base = appset.lfr.man_speed;
        turn_base = 0;
        break;  
    }
    case(M_BACKWARD):
    {
        speed_base = -appset.lfr.man_speed;
        turn_base = 0;
        break;  
    }
    case(M_LEFT):
    {
        speed_base = 0;
        turn_base = -appset.lfr.man_speed;
        break;  
    }
    case(M_RIGHT):
    {
        speed_base = 0;
        turn_base = appset.lfr.man_speed;
        break;  
    }
    case(M_FORWARD_LEFT):
    {
        speed_base = appset.lfr.man_speed;
        turn_base = -speed;
        break;  
    }
    case(M_FORWARD_RIGHT):
    {
        speed_base = appset.lfr.man_speed;
        turn_base = speed;
        break;  
    }
    case(M_BACKWARD_LEFT):
    {
        speed_base = -appset.lfr.man_speed;
        turn_base = speed;
        break;  
    }
    case(M_BACKWARD_RIGHT):
    {
        speed_base = -appset.lfr.man_speed;
        turn_base = -speed;
        break;  
    }
    default:
    {
        MOS_FATAL(E_NUM_MC);
        break;
    }
    }
}
