#include <MGui.h>
#include <DebugPrint.h>
#include "MToggleButton.h"

enum TOGGLEBUTTON_EVENT{
    EV_OFF_PRESSED,
    EV_OFF_RELEASED,
    EV_ON_PRESSED,
    EV_ON_RELEASED
};

MToggleButton::MToggleButton(int x, int y, int color_on, int color_off, int size_x, int size_y,
                             MEventhandler *ev_handler,
                             int ev_on, int ev_off,
                             int maxlen,
                             void (*draw_off)(int x, int y, int color, int bg_color, int size),
                             void (*draw_on)(int x, int y, int color, int bg_color, int size))
    :
    b_off(x, y, color_off, size_x, size_y, draw_off, this, EV_OFF_PRESSED, EV_OFF_RELEASED),
    b_on(x, y, color_on, size_x, size_y, draw_on, this, EV_ON_PRESSED, EV_ON_RELEASED),
    label(x+size_x+TOGGLE_BUTTON_SPACER,
          y+(size_y-FONT_PT_Y*FONT_SIZE)/2,
          color_off, BG_COLOR, maxlen, FONT_SIZE)
{
    this->ev_handler = ev_handler;
    this->ev_on = ev_on;
    this->ev_off = ev_off;
    b_off.draw_frame = false;
    b_on.draw_frame = false;
    label.align = ALIGN_LEFT;
}

void MToggleButton::set_text(String text)
{
    label.set_text(text);
}

void MToggleButton::set(bool on)
{
    this->on = on;
    draw();
}

void MToggleButton::draw()
{
    if (on)
        b_on.draw();
    else
        b_off.draw();
    label.draw();
}

void MToggleButton::pressed(int x, int y)
{
    if (on)
        b_on.pressed(x, y);
    else
        b_off.pressed(x, y);
}

void MToggleButton::released(int x, int y)
{
    if (on)
        b_on.released(x, y);
    else
        b_off.released(x, y);
}


void MToggleButton::action(int e)
{
    DEBUGP("Togglebutton Action: ");
    DEBUGP_VAR(e);
    switch(e)
    {
    case EV_OFF_PRESSED:
        DEBUGP_LN(" off pressed");
        set(true);
        ev_handler->action(ev_on);
        break;
    case EV_OFF_RELEASED:
        DEBUGP_LN(" off released");
        break;
    case EV_ON_PRESSED:
        DEBUGP_LN(" on pressed");
        set(false);
        ev_handler->action(ev_off);
        break;
    case EV_ON_RELEASED:
        DEBUGP_LN(" on released");
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}
