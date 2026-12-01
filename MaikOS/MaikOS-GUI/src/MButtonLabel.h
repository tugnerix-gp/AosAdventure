#ifndef MBUTTON_LABEL_H_
#define MBUTTON_LABEL_H_

#include "MEventhandler.h"
#include "MButton.h"
#include "MLabel.h"

#define LABEL_BORDER 4
#define LABEL_ROUND_CORNER 4

class MButtonLabel : public MButton, public MLabel
{
private:
    int x;
    int y;
    int size_x;
    int size_y;
public:
    MButtonLabel(int x, int y, int color, int maxlen,
                 MEventhandler *ev_handler, int ev_pressed, int ev_released);
    void draw();
    bool pressed(int x, int y);
    bool released(int x, int y);
};




#endif
