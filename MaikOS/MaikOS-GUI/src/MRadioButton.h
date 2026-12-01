#ifndef MRADIOBUTTON_H_
#define MRADIOBUTTON_H_

#include "MToggleButton.h"


class MRadioButton : public MToggleButton
{
private:

public:
    MRadioButton(int x, int y, int color_selected, int color_unselected, int size,
                 MEventhandler *ev_handler,
                 int ev_selected, int ev_unselected,
                 int maxlen);

};


#endif
