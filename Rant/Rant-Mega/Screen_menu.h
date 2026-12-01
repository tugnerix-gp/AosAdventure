#ifndef SCREEN_MENU_H_
#define SCREEN_MENU_H_

#include <MButtonIcon.h>
#include <MScreen.h>
#include <MLabel.h>

class ScreenMenu : public MScreen
{
private:
    MLabel l_text;
    MButtonIcon b_home;
    MButtonIcon b_game;
    MButtonIcon b_sensor;
    MButtonIcon b_settings;
    MButtonIcon b_system;
public:
    ScreenMenu();
    void draw();
    void pressed(int x, int y);
    void released(int x, int y);
    void action(int e);

};



#endif
