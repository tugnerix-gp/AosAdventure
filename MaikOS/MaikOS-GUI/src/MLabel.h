#ifndef MLABEL_H_
#define MLABEL_H_

#include <string.h>

#define FONT_PT_X 5
#define FONT_PT_Y 8

#define FONT_SIZE 2

enum TEXT_ALIGN
{
    ALIGN_LEFT,
    ALIGN_CENTER,
    ALIGN_RIGHT
};

class MLabel
{
protected:
    int x;
    int y;
    int color;
    int bg_color;
    int8_t maxlen;
    int8_t font_size;
    String text;

public:
    enum TEXT_ALIGN align = ALIGN_LEFT;

    MLabel(int x, int y, int color, int bg_color,
           int8_t maxlen, int8_t font_size);
    virtual void draw();
    void set_text(String text);
};



#endif
