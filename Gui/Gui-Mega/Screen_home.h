#ifndef SCREEN_HOME_H_
#define SCREEN_HOME_H_

#include <MButtonIcon.h>
#include <MScreen.h>
#include <MLabel.h>

#define TASK_INTERVAL_HOME (1000L) 

class ScreenHome : public MScreen
{
private:
    MLabel l_text;
    MButtonIcon b_menu;
    MLabel l_date;
    MLabel l_time;
    void date_time();

public:
    ScreenHome();
    void run();
    void draw();
    void pressed(int x, int y);
    void released(int x, int y);
    void action(int e);

};



#endif
