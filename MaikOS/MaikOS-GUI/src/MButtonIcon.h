#ifndef MBUTTON_ICON_H_
#define MBUTTON_ICON_H_

#include "MEventhandler.h"
#include "MButton.h"
#include "MIcon.h"

#define ICON_BORDER 5
#define ICON_ROUND_CORNER 5

class MButtonIcon : public MButton, public MIcon
{
private:
public:
    bool draw_frame = true;

    MButtonIcon(int x, int y, int color, int size_x, int size_y, draw_f_t draw_f,
                MEventhandler *ev_handler, int ev_pressed, int ev_released);
    void draw();
    bool pressed(int x, int y);
    bool released(int x, int y);
};




#endif
