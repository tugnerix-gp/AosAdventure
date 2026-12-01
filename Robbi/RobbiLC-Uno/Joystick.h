#ifndef JOYSTICK_H_
#define JOYSTICK_H_

#include <Bounce2.h>
#include <Task.h>
#include "Application.h"

enum JOYSTICK_STATE
{
    JS_SERVO,
    JS_DRIVE
};
    
class Joystick : public Task
{
private:
    int X1 = 0;
    int Y1 = 0;
    int X2 = 0;
    int Y2 = 0;

    enum JOYSTICK_STATE state = JS_SERVO;

    Bounce2::Button button1 = Bounce2::Button();
    Bounce2::Button button2 = Bounce2::Button();

public:
    Joystick():Task(TASK_INTERVALL_JOYSTICK){};
    void setup();
    void run();
};


extern Joystick joystick;

#endif



