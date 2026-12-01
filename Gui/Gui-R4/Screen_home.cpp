//#define DEBUG

#include <MGui.h>
#include <MGrafics.h>
#include "Screen_home.h"
#include "Modules.h"
#include "RTC.h"
#include "math.h"

enum SCREEN_HOME_EVENT{
    EV_B_MENU_PRESSED,
    EV_B_MENU_RELEASED
};

ScreenHome::ScreenHome()
    :
    MScreen(TASK_INTERVAL_HOME),
    l_text(4, 4, GREEN, BG_COLOR, 10, 3), 
    b_menu(180+6, 6, YELLOW, 48, 48, MIcon::draw_menu, this,
           EV_B_MENU_PRESSED, EV_B_MENU_RELEASED),
    l_date(4, 60+4, YELLOW, BG_COLOR, 20, 2), 
    l_time(4, 100+4, GREEN, BG_COLOR, 20, 2) 
{
    l_text.set_text(F("Home"));
}

void ScreenHome::draw()
{
    //MIcon::draw_home(4, 4, GREEN, BG_COLOR, 32);
    l_text.draw();
    b_menu.draw();
    MGrafics::clock_ring(120, 220, 80, YELLOW);
    date_time();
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
        break;
    case EV_B_MENU_RELEASED:
        DEBUGP_LN("B Menu released");
        mgui.set_screen(&screen_menu);
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}

void ScreenHome::date_time()
{
    char buf[32];
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_WEB, &now);
    l_date.set_text(buf);
    l_date.draw();
    strftime(buf, sizeof(buf), TIME_PATTERN_WEB, &now);
    l_time.set_text(buf);
    l_time.draw();

    int8_t h = now.tm_hour%12;
    int8_t m = now.tm_min;
    int8_t s = now.tm_sec;

    MGrafics::clock_pointers(120, 220, 70, WHITE, h, m, s);
}

void ScreenHome::run()
{
    date_time();
}
