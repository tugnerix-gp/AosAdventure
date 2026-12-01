#ifndef SCREEN_SETTINGS_H_
#define SCREEN_SETTINGS_H_

#include <MButtonIcon.h>
#include <MScreen.h>
#include <MLabel.h>
#include <MCheckbox.h>
#include <MButtonLabel.h>

class ScreenSettings : public MScreen
{
private:
    MLabel l_text;
    MButtonIcon b_menu;
    MCheckbox cb_dhcp;
    MCheckbox cb_telnet;
    MCheckbox cb_ntp;
    MCheckbox cb_mqtt;
    //MLabel l_ip;
    MButtonLabel b_ip;

public:
    ScreenSettings();
    void draw();
    void pressed(int x, int y);
    void released(int x, int y);
    void action(int e);

};



#endif
