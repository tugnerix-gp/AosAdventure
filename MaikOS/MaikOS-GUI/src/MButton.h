#ifndef MBUTTON_H_
#define MBUTTON_H_

#include "MEventhandler.h"

class MButton
{
protected:
    MEventhandler *ev_handler;
    int ev_pressed;
    int ev_released;

    
public:
    MButton(MEventhandler *ev_handler, int ev_pressed, int ev_released);
    void virtual draw() = 0;
    bool virtual pressed(int x, int y) = 0;
    bool virtual released(int x, int y) = 0;
};




#endif
