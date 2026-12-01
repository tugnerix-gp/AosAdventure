#ifndef MSCREEN_H_
#define MSCREEN_H_

#include <Task.h>
#include "MEventhandler.h"

#define TASK_INTERVAL_SCREEN (10 * 1000L)

class MScreen : public MEventhandler, public Task
{
private:
public:
    MScreen():Task(TASK_INTERVAL_SCREEN){};
    MScreen(unsigned long interval):Task(interval){};
    virtual void draw()=0;
    virtual void pressed(int x, int y)=0;
    virtual void released(int x, int y)=0;

};



#endif
