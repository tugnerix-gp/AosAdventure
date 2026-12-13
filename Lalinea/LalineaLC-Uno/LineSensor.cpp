
#include "Moduls.h"


void LineSensor::line_change()
{
    int16_t pos;
    enum LINE_POS_STATE sensorState = osoyoo.read(&pos);
        
    switch (line_state){
    case LS_OFF_LINE:
    {
        switch(sensorState)
        {
        case LINE_POS_NO_LINE:
            /* no state change */
            follower.line_change(line_state, pos);
            break;
        case LINE_POS_VALID:
            if (pos == 0){
                line_state = LS_ON_LINE;
                follower.line_change(line_state, pos);
            } else if (pos > 0){
                line_state = LS_RIGHT_ON;
                follower.line_change(line_state, pos);
            } else {
                line_state = LS_LEFT_ON;
                follower.line_change(line_state, pos);
            }
            break;
        default:
        {
            break;
        }
        }
        break;
    }
    case LS_ON_LINE:
    {
        switch(sensorState)
        {
        case LINE_POS_NO_LINE:
            line_state = LS_OFF_LINE;
            follower.line_change(line_state, pos);
            break;
        case LINE_POS_VALID:
            if (pos == 0){
                /* no state change */
                follower.line_change(line_state, pos);
            } else if (pos > 0){
                line_state = LS_RIGHT_ON;
                follower.line_change(line_state, pos);
            } else {
                line_state = LS_LEFT_ON;
                follower.line_change(line_state, pos);
            }
            break;
        default:
        {
            break;
        }
        }
        break;
    }
    case LS_LEFT_ON:
    {
        switch(sensorState)
        {
        case LINE_POS_NO_LINE:
            line_state = LS_LEFT_OFF;
            follower.line_change(line_state, pos);
            break;
        case LINE_POS_VALID:
            if (pos == 0){
                line_state = LS_ON_LINE;
                follower.line_change(line_state, pos);
            } else if (pos > 0){
                line_state = LS_RIGHT_ON;
                follower.line_change(line_state, pos);
            } else {
                /* no state change */
                follower.line_change(line_state, pos);
            }
            break;
        default:
        {
            break;
        }
        }
        break;
    }
    case LS_RIGHT_ON:
    {
        switch(sensorState)
        {
        case LINE_POS_NO_LINE:
            line_state = LS_RIGHT_OFF;
            follower.line_change(line_state, pos);
            break;
        case LINE_POS_VALID:
            if (pos == 0){
                line_state = LS_ON_LINE;
                follower.line_change(line_state, pos);
            } else if (pos > 0){
                /* no state change */
                follower.line_change(line_state, pos);
            } else {
                line_state = LS_LEFT_ON;
                follower.line_change(line_state, pos);
            }
            break;
        default:
        {
            break;
        }
        }
        break;
    }
    case LS_LEFT_OFF:
    {
        switch(sensorState)
        {
        case LINE_POS_NO_LINE:
            /* no state change */
            follower.line_change(line_state, pos);
            break;
        case LINE_POS_VALID:
            if (pos == 0){
                line_state = LS_ON_LINE;
                follower.line_change(line_state, pos);
            } else if (pos > 0){
                line_state = LS_RIGHT_ON;
                follower.line_change(line_state, pos);
            } else {
                line_state = LS_LEFT_ON;
                follower.line_change(line_state, pos);
            }
            break;
        default:
        {
            break;
        }
        }
        break;
    }
    case LS_RIGHT_OFF:
    {
        switch(sensorState)
        {
        case LINE_POS_NO_LINE:
            /* no state change */
            follower.line_change(line_state, pos);
            break;
        case LINE_POS_VALID:
            if (pos == 0){
                line_state = LS_ON_LINE;
                follower.line_change(line_state, pos);
            } else if (pos > 0){
                line_state = LS_RIGHT_ON;
                follower.line_change(line_state, pos);
            } else {
                line_state = LS_LEFT_ON;
                follower.line_change(line_state, pos);
            }
            break;
        default:
        {
            break;
        }
        }
        break;
    }
    default:
    {
        MOS_FATAL(E_NUM_LS);
        break;
    }
    }
}


void LineSensor::run()
{
    if (run_test){
        int16_t pos;
        //enum LINE_POS_STATE sensorState = makeblock.read(&pos);
        //enum LINE_POS_STATE sensorState = pololu.read(&pos);
        enum LINE_POS_STATE sensorState = osoyoo.read(&pos);
        
        if (sensorState == LINE_POS_NO_LINE){
            LOGP_LN("NO Line");
        } else {
            LOGP("Line pos: ");
            LOGP_VAR_LN(pos);
        }
    }
}
