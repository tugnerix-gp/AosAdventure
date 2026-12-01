#include <DateTimePattern.h>
#include "Controller.h"
#include "Modules.h"

Controller controller;    

Controller::Controller()
    :Task(CONTROLLER_TASK_INTERVAL)
{
}

void Controller::run()
{
    // set time allways, also if there is no link or time is false
#ifdef USE_MATRIX
    char buf[32];
    time_t now;
    tm tm;
    time(&now);
    localtime_r(&now, &tm);
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &tm);
    matrix.set_msg(buf,0); // hh:mm
    if(++i >= SET_DATE_COUNTER){
        i = 0;
        strftime(buf, sizeof(buf), DATE_PATTERN_WEB, &tm);
        matrix.set_msg(buf,9); // dd.Mmm.yyyy
    }
#endif
}
