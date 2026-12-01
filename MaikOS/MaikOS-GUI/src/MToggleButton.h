#ifndef MTOGGLEBUTTON_H_
#define MTOGGLEBUTTON_H_

#include "MEventhandler.h"
#include "MButtonIcon.h"
#include "MLabel.h"

#define TOGGLE_BUTTON_SPACER 4

class MToggleButton : public MEventhandler
{
protected:
    bool on = false;
    MButtonIcon b_off;
    MButtonIcon b_on;
    MLabel label;
    MEventhandler *ev_handler;
    int ev_off;
    int ev_on;

public:
    MToggleButton(int x, int y, int color_on, int color_off, int size_x, int size_y,
                  MEventhandler *ev_handler,
                  int ev_on, int ev_off,
                  int maxlen,
                  void (*draw_off)(int x, int y, int color, int bg_color, int size),
                  void (*draw_on)(int x, int y, int color, int bg_color, int size));
    void action(int e);
    void set_text(String text);
    void set(bool on);
    void draw();
    void pressed(int x, int y);
    void released(int x, int y);

};


#endif
