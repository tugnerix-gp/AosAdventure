#include <DebugPrint.h>
#include "MCheckbox.h"

MCheckbox::MCheckbox(int x, int y, int color_checked, int color_unchecked, int size,
                     MEventhandler *ev_handler,
                     int ev_checked, int ev_unchecked,
                     int maxlen)
    :
    MToggleButton(x, y, color_checked, color_unchecked, size, size, ev_handler, ev_checked, ev_unchecked, maxlen,
                  MIcon::draw_checkbox_off, MIcon::draw_checkbox_on)
{
}
