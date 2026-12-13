#include "Moduls.h"

#define MAX_I_CNT    100



void Follower::start()
{
    if (control_state != LF_STOP){
        return; /* already started */
    }
    control_state = LF_START;
    sonic.start();
    line.run_test = false; // stop line sensor test if running
}

void Follower::stop()
{
    sonic.stop();
    dc_motor.stop();
    control_state = LF_STOP;
}

void Follower::loop()
{
    if (control_state == LF_START){
        if (sonic.get_distance() < 20){
            dc_motor.stop();
        } else {
            line.line_change();
            dc_motor.drive(speed + turn, speed - turn);
            sonic.set_angle(-turn/2);
        }
    }
}

void Follower::do_pid(int16_t error)
{
    P = error;
    if (I == 0)
        I_cnt = 0;
    I_cnt++;
    if (I_cnt < MAX_I_CNT)
        I = I + error;
    D = error - last_error;
    last_error = error;
    //turn = (P*appset.lfr.Kp) / LINE_POS_RIGHT; // P-Regler
    //turn = (P*appset.lfr.Kp + D*appset.lfr.Kd) / LINE_POS_RIGHT; // PD-Regler
    // PID-Regler
    turn = (P*appset.lfr.Kp +
            (I*appset.lfr.Ki)/MAX_I_CNT +
            D*appset.lfr.Kd) / LINE_POS_RIGHT;
}

void Follower::line_change(enum LS_STATE line_state, int16_t pos)
{
   
    switch(line_state)
    {
    case (LS_OFF_LINE):
    {
    	DEBUGP_LN("OFF LINE");
        speed = 0;
        I = 0;
        if (random(100) >= 50){
            // Right
            turn = (appset.lfr.lfr_speed);
        } else {
            // Left
            turn = -(appset.lfr.lfr_speed);
        }
    	break;
    }
    case (LS_ON_LINE):
    {
        DEBUGP_LN("ON LINE");
        speed = appset.lfr.lfr_speed;
        turn = 0;
        break;
    }
    case (LS_LEFT_ON):
    {
    	DEBUGP_LN("LEFT ON");
        speed = appset.lfr.lfr_speed;
        do_pid(pos);    
    	break;
    }
    case (LS_RIGHT_ON):
    {
    	DEBUGP_LN("RIGHT ON");
        speed = appset.lfr.lfr_speed;
        do_pid(pos);
    	break;
    }
    case (LS_LEFT_OFF):
    {
    	DEBUGP_LN("LEFT OFF");
        speed = 0;
        turn = -(appset.lfr.lfr_speed);
        I = 0;
    	break;
    }
    case (LS_RIGHT_OFF):
    {
    	DEBUGP_LN("RIGHT OFF");
        speed = 0;
        turn = (appset.lfr.lfr_speed);
        I = 0;
    	break;
    }
    default:
    {
        stop();
        MOS_FATAL(E_NUM_LF);
        break;
    }   
    }
}
