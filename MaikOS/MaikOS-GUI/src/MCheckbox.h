#ifndef MCHECKBOX_H_
#define MCHECKBOX_H_

#include "MToggleButton.h"


class MCheckbox : public MToggleButton
{
private:

public:
    MCheckbox(int x, int y, int color_checked, int color_unchecked, int size,
              MEventhandler *ev_handler,
              int ev_checked, int ev_unchecked,
              int maxlen);

};


#endif
