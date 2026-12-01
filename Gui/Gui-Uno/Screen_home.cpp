#define DEBUG

#include <MGui.h>
#include <MGrafics.h>
#include <MIcon.h>
#include "Screen_home.h"
#include "Modules.h"

enum SCREEN_HOME_EVENT{
    EV_B_MENU_PRESSED,
    EV_B_MENU_RELEASED
};

ScreenHome::ScreenHome()
    :
    l_text(40, 4, GREEN, BG_COLOR, 10, 3), 
    b_menu(200+4, 4, YELLOW, 32, 32, MIcon::draw_menu, this,
           EV_B_MENU_PRESSED, EV_B_MENU_RELEASED),
    l_menu(4, 80, RED, BG_COLOR, 10, 2) 
{
    l_text.set_text(F("Home"));
    l_menu.set_text(F("Menu"));
}

void ScreenHome::draw()
{
    MIcon::draw_home(4, 4, GREEN, BG_COLOR, 32);
    l_text.draw();
    b_menu.draw();
    l_menu.draw();
}

void ScreenHome::pressed(int x, int y)
{
    b_menu.pressed(x, y);
}

void ScreenHome::released(int x, int y)
{
    b_menu.released(x, y);
}

void ScreenHome::action(int e)
{
    DEBUGP("Screen Home Action: ");
    DEBUGP_VAR_LN(e);
    switch(e)
    {
    case EV_B_MENU_PRESSED:
        DEBUGP_LN("B Menu pressed");
        l_menu.set_text(F("Pressed"));
        l_menu.draw();
        break;
    case EV_B_MENU_RELEASED:
        DEBUGP_LN("B Menu released");
        l_menu.set_text(F("Released"));
        l_menu.draw();
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}


void ScreenHome::run()
{
}
