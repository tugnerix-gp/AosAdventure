
#ifndef LF_CONTROL_H_
#define LF_CONTROL_H

#include "LineSensor.h"

enum LF_STATE{
    LF_STOP,
    LF_START
};


class Follower
{
private:
    int16_t speed = 0;
    int16_t turn = 0;
    
    int32_t P = 0;
    int32_t I = 0;
    int16_t I_cnt;
    int32_t D = 0;
    int16_t last_error = 0;
    
    enum LF_STATE control_state = LF_STOP;

    void do_pid(int16_t error);

public:
    void start();
    void stop();
    void loop();
    void line_change(enum LS_STATE line_state, int16_t pos);
};


#endif // LF_CONTROL_H_
