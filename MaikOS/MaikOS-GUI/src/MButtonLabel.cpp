#include "MGui.h"
#include "MButtonLabel.h"


MButtonLabel::MButtonLabel(int x, int y, int color, int maxlen,
                           MEventhandler *ev_handler, int ev_pressed, int ev_released)
    : MButton(ev_handler, ev_pressed, ev_released),
      MLabel(x+LABEL_BORDER, y+LABEL_BORDER, color,  FRAME_COLOR, maxlen, FONT_SIZE)
{
    this->x = x;
    this->y = y;
    size_x = (FONT_PT_X*FONT_SIZE+FONT_SIZE)*maxlen + 2*LABEL_BORDER;
    size_y = FONT_PT_Y*FONT_SIZE + 2*LABEL_BORDER;
}

void MButtonLabel::draw()
{
    tft.fillRoundRect(x, y, size_x, size_y, LABEL_ROUND_CORNER, FRAME_COLOR);
    MLabel::draw();
}

bool MButtonLabel::pressed(int x, int y)
{
    if (x < this->x) goto not_me;
    if (x > this->x + size_x) goto not_me;
    if (y < this->y) goto not_me;
    if (y > this->y + size_y) goto not_me;
    tft.drawRoundRect(this->x, this->y, size_x, size_y, LABEL_ROUND_CORNER, FG_COLOR);
    ev_handler->action(ev_pressed);
    return true;
not_me:
    return false;
}

bool MButtonLabel::released(int x, int y)
{
    if (x < this->x) goto not_me;
    if (x > this->x + size_x) goto not_me;
    if (y < this->y) goto not_me;
    if (y > this->y + size_y) goto not_me;
    tft.drawRoundRect(this->x, this->y, size_x, size_y, LABEL_ROUND_CORNER, FRAME_COLOR);
    ev_handler->action(ev_released);
    return true;
not_me:
    return false;
}
