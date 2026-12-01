#include "MGui.h"
#include "MButtonIcon.h"

MButtonIcon::MButtonIcon(int x, int y, int color, int size_x, int size_y,
                 draw_f_t draw_f,
                 MEventhandler *ev_handler,
                 int ev_pressed, int ev_released)
    : MButton(ev_handler, ev_pressed, ev_released),
      MIcon(x, y, color, FRAME_COLOR, size_x, size_y, draw_f)
{
}

void MButtonIcon::draw()
{
    if (draw_frame) tft.fillRoundRect(x, y, size_x, size_y, ICON_ROUND_CORNER, FRAME_COLOR);
    draw_f(x+ICON_BORDER, y+ICON_BORDER, color, FRAME_COLOR, size_y-2*ICON_BORDER);
}

bool MButtonIcon::pressed(int x, int y)
{
    if (x < this->x) goto not_me;
    if (x > this->x + size_x) goto not_me;
    if (y < this->y) goto not_me;
    if (y > this->y + size_y) goto not_me;
    if (draw_frame) tft.drawRoundRect(this->x, this->y, size_x, size_y, ICON_ROUND_CORNER, FG_COLOR);
    ev_handler->action(ev_pressed);
    return true;
not_me:
    return false;
}

bool MButtonIcon::released(int x, int y)
{
    if (x < this->x) goto not_me;
    if (x > this->x + size_x) goto not_me;
    if (y < this->y) goto not_me;
    if (y > this->y + size_y) goto not_me;
    if (draw_frame) tft.drawRoundRect(this->x, this->y, size_x, size_y, ICON_ROUND_CORNER, FRAME_COLOR);
    ev_handler->action(ev_released);
    return true;
not_me:
    return false;
}
