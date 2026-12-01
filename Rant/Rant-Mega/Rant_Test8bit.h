#ifndef RANT_TEST8BIT_H_
#define RANT_TEST8BIT_H_

#define SIZE_8BIT 256
#define TASK_INTERVAL_RANT_TEST8BIT (50L) 

#include <Task.h>

class RantTest8Bit : public Task
{
private:
    
public:
    uint16_t count[SIZE_8BIT] = {0};

    RantTest8Bit();
    ~RantTest8Bit();
    void run();
    void print();
    
};

#endif
