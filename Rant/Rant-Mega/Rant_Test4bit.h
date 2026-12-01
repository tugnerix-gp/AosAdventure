#ifndef RANT_TEST4BIT_H_
#define RANT_TEST4BIT_H_

#define SIZE_4BIT 16
#define TASK_INTERVAL_RANT_TEST4BIT (50L) 

#include <Task.h>

class RantTest4Bit : public Task
{
private:
    
public:
    unsigned long count[SIZE_4BIT] = {0};

    RantTest4Bit();
    ~RantTest4Bit();
    void run();
    void print();
    
};

#endif
