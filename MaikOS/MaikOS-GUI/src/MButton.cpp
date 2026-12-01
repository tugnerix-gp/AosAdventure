#include "MGui.h"
#include "MButton.h"

MButton::MButton(MEventhandler *ev_handler,
                 int ev_pressed, int ev_released)
{
    this->ev_handler = ev_handler;
    this->ev_pressed = ev_pressed;
    this->ev_released = ev_released;
}
