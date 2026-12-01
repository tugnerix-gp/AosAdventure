//#define DEBUG

#include <MGui.h>
#include "Screen_menu.h"
#include "Modules.h"

enum SCREEN_MENU_EVENT{
    EV_B_HOME_PRESSED,
    EV_B_HOME_RELEASED,
    EV_B_SETTINGS_PRESSED,
    EV_B_SETTINGS_RELEASED,
    EV_B_SYSTEM_PRESSED,
    EV_B_SYSTEM_RELEASED
};

ScreenMenu::ScreenMenu()
    :
    l_text(40, 4, YELLOW, BG_COLOR, 10, 3), 
    b_home(240+8, 8, GREEN, 64, 64, MIcon::draw_home, this,
             EV_B_HOME_PRESSED, EV_B_HOME_RELEASED),
    b_settings(8, 160+8, ORANGE, 64, 64, MIcon::draw_settings,
               this, EV_B_SETTINGS_PRESSED, EV_B_SETTINGS_RELEASED),
    b_system(80+8, 160+8, CYAN, 64, 64, MIcon::draw_computer,
             this, EV_B_SYSTEM_PRESSED, EV_B_SYSTEM_RELEASED)
{
    l_text.set_text(F("Menu"));
}

void ScreenMenu::draw()
{
    MIcon::draw_menu(4, 4, YELLOW, BG_COLOR, 32);
    l_text.draw();
    b_home.draw();
    b_settings.draw();
    b_system.draw();
}

void ScreenMenu::pressed(int x, int y)
{
    b_home.pressed(x, y);
    b_settings.pressed(x, y);
    b_system.pressed(x, y);
}

void ScreenMenu::released(int x, int y)
{
    b_home.released(x, y);
    b_settings.released(x, y);
    b_system.released(x, y);
}

void ScreenMenu::action(int e)
{
    DEBUGP("Screen Menu Action: ");
    DEBUGP_VAR_LN(e);
    switch(e)
    {
    case EV_B_HOME_PRESSED:
        DEBUGP_LN("B Home pressed");
        break;
    case EV_B_HOME_RELEASED:
        DEBUGP_LN("B Home released");
        mgui.set_screen(&screen_home);
        break;
    case EV_B_SETTINGS_PRESSED:
        DEBUGP_LN("B Settings pressed");
        break;
    case EV_B_SETTINGS_RELEASED:
        DEBUGP_LN("B Settings released");
        mgui.set_screen(&screen_settings);
        break;
    case EV_B_SYSTEM_PRESSED:
        DEBUGP_LN("B System pressed");
        break;
    case EV_B_SYSTEM_RELEASED:
        DEBUGP_LN("B System released");
        mgui.set_screen(&screen_system);
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}
