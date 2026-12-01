#include <DebugPrint.h>
#include "MOnOffSwitch.h"

MOnOffSwitch::MOnOffSwitch(int x, int y, int color_on, int color_off, int size,
                           MEventhandler *ev_handler,
                           int ev_on, int ev_off,
                           int maxlen)
    :
    MToggleButton(x, y, color_on, color_off, 2*size, size, ev_handler, ev_on, ev_off, maxlen,
                  MIcon::draw_switch_off, MIcon::draw_switch_on)
{
}
