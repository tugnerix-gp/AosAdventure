#ifndef SCREEN_SYSTEM_H_
#define SCREEN_SYSTEM_H_

#include <MButtonIcon.h>
#include <MButtonLabel.h>
#include <MScreen.h>
#include <MOnOffSwitch.h>
#include <MLabel.h>

class ScreenSystem : public MScreen
{
private:
    MLabel l_text;
    MButtonIcon b_menu;
    MLabel l_app;
    MLabel l_version;
    MLabel l_built;
    MLabel l_board;
    MLabel l_mem;
    MLabel l_loglevel;
    MButtonIcon b_ll_plus;
    MLabel l_ll_value;
    MButtonIcon b_ll_minus;
    MLabel l_eprom;
    MButtonLabel b_clear;
    MLabel l_settings;
    MButtonLabel b_save;
    MButtonLabel b_default;
    MLabel l_system;
    MButtonLabel b_reset;
    MOnOffSwitch s_sdcard;
    MLabel l_status;
public:
    ScreenSystem();
    void draw();
    void pressed(int x, int y);
    void released(int x, int y);
    void action(int e);

};



#endif
