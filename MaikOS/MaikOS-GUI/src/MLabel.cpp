#include "MGui.h"
#include "MLabel.h"


MLabel::MLabel(int x, int y, int color, int bg_color,
               int8_t maxlen, int8_t font_size)
{
    this->x = x;
    this->y = y;
    this->color = color;
    this->bg_color = bg_color;
    this->maxlen = maxlen;
    this->font_size = font_size;
    //this->text.reserve(maxlen); // needs more ram
}

void MLabel::draw()
{
    int offset;
    int cxp = FONT_PT_X * font_size + font_size;
    int mxp = cxp*maxlen;
    if (align == ALIGN_CENTER){
        offset = (mxp - cxp*text.length())/2;
    } else if (align == ALIGN_LEFT){
        offset = 0;
    } else if (align == ALIGN_RIGHT){
        offset = mxp - cxp*text.length();
    } else {
        // not valid alignment, use left alignment
        offset = 0;
    }
    tft.fillRect(x, y, mxp, FONT_PT_Y * font_size + font_size, bg_color);
    tft.setCursor(x+offset, y);
    tft.setTextColor(color);
    tft.setTextSize(font_size);
    tft.print(text);
}


void MLabel::set_text(String text)
{
    this->text = text.substring(0, maxlen);
}
