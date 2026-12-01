#ifndef CONTROLLER_H_
#define CONTROLLER_H_

#include <Task.h>

#define CONTROLLER_TASK_INTERVAL (20*1000L)
#define SET_DATE_COUNTER ((5*60*1000L) / CONTROLLER_TASK_INTERVAL)


class Controller : public Task
{
private:
    int i = 0;
    
    void run();
public:
    Controller();
};

extern Controller controller;    

#endif
