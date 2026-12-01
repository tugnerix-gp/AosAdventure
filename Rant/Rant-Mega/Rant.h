#ifndef RANT_H_
#define RANT_H_

#include "Task.h"

#define TASK_INTERVAL_RANT (1L) 

class Rant : public Task
{
private:
    uint32_t bits;
    uint8_t  bit_count;
    
public:
    unsigned long zero_count;
    unsigned long one_count;

    Rant():Task(TASK_INTERVAL_RANT){};
    void setup();
    void run();

    bool get(uint32_t *buf);
    uint32_t getl_b();
    uint16_t gets_b();
};

extern Rant rant;

#endif
