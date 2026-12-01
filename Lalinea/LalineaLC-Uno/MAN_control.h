#ifndef MAN_CONTROL_H_
#define MAN_CONTROL_H_

#include <Task.h>
#include "Application.h"

enum M_STATE{
    M_STOP,
    M_FORWARD,
    M_BACKWARD,
    M_LEFT,
    M_RIGHT,
    M_FORWARD_LEFT,
    M_FORWARD_RIGHT,
    M_BACKWARD_LEFT,
    M_BACKWARD_RIGHT
};

class MAN_control : public Task
{
private:
    bool running = false;
    int16_t speed;
    int16_t turn;
    int16_t speed_base;
    int16_t turn_base;
    
    void calc_speed(int16_t base);
    void calc_turn(int16_t base);
    void run();
public:
    MAN_control():Task(TASK_INTERVAL_MAN_CONTROL){};
    void start();
    void stop();
    void control(enum M_STATE state);
};

#endif
