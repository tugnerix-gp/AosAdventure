#ifndef MONOFFSWITCH_H_
#define MONOFFSWITCH_H_

#include "MToggleButton.h"


class MOnOffSwitch : public MToggleButton
{
private:

public:
    MOnOffSwitch(int x, int y, int color_on, int color_off, int size,
                 MEventhandler *ev_handler,
                 int ev_on, int ev_off,
                 int maxlen);

};


#endif
