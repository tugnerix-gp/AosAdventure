#include <DebugPrint.h>
#include "MRadioButton.h"

MRadioButton::MRadioButton(int x, int y, int color_selected, int color_unselected, int size,
                           MEventhandler *ev_handler,
                           int ev_selected, int ev_unselected,
                           int maxlen)
    :
    MToggleButton(x, y, color_selected, color_unselected,
                  size, size, ev_handler, ev_selected, ev_unselected, maxlen,
                  MIcon::draw_radio_off, MIcon::draw_radio_on)
{
}
