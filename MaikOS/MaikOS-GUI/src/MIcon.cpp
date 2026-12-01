#include "MGui.h"
#include "MIcon.h"



MIcon::MIcon(int x, int y, int color, int bg_color, int size_x, int size_y,
             draw_f_t draw_f)
{
    this->x = x;
    this->y = y;
    this->color = color;
    this->bg_color = bg_color;
    this->size_x = size_x;
    this->size_y = size_y;
    this->draw_f = draw_f;
}

void MIcon::draw()
{
    draw_f(x, y, color, bg_color, size_y);
}


// large icons

void MIcon::draw_off(int x, int y, int color, int bg_color, int size)
{
    int r1 = size/2 - size/10;
    int r2 = size/2 - size/5;
    int c = size/2;
    int c_x = x + c;
    int c_y = y + c;
    
    tft.fillCircle(c_x, c_y ,r1 , color);
    tft.fillCircle(c_x, c_y ,r2 , bg_color);
    tft.fillRect(x + size/2 - size/10, y, size/5, size/3, bg_color);
    tft.fillRect(x + size/2 - size/20, y, size/10, size/3, FG_COLOR);
}

void MIcon::draw_time(int x, int y, int color, int bg_color, int size)
{
    int r1 = size/2;
    int r2 = size/2 - size/10;
    int r3 = size/3;
    int c_x = x + r1;
    int c_y = y + r1;
    tft.fillCircle(c_x, c_y ,r1 , color);
    tft.fillCircle(c_x, c_y ,r2 , BG_COLOR);
    tft.fillRect(c_x, c_y - r3, 2, r3 , FG_COLOR);
    tft.drawLine(c_x, c_y, c_x - r3, c_y + r3, FG_COLOR);
}

void MIcon::draw_menu(int x, int y, int color, int bg_color, int size)
{
    int d = size/5;
    int hd = size/10;
    
    tft.fillRoundRect(x, y, size, d, d, color);
    tft.fillRoundRect(x, y + size/2 - hd, size, d, d, color);
    tft.fillRoundRect(x, y + size - d, size, d, d, color);
}

void MIcon::draw_settings(int x, int y, int color, int bg_color, int size)
{
    int d = size/10;
    int hd = size/20;
    
    tft.fillRect(x, y + d, size, d, color);
    tft.fillRect(x, y + size/2-hd , size, d, color);
    tft.fillRect(x, y + size-2*d, size, d, color);

    tft.fillCircle(x + size/4 , y+d+hd, d+hd, FG_COLOR);
    tft.fillCircle(x + 3*size/4, y+size/2, d+hd, FG_COLOR);
    tft.fillCircle(x + size/4, y+size-d-hd, d+hd, FG_COLOR);
}

void MIcon::draw_statistic(int x, int y, int color, int bg_color, int size)
{
    int d = size/5;
    int hd = size/10;
    int qd = size/20;

    int hs = size/2;
    int ts = size/3;
    int tts = 2*size/3;
    
    tft.fillRect(x, y, qd, size, color);
    tft.fillRect(x, y+size-qd, size, qd, color);

    tft.fillRect(x + hd, y + tts, d, ts, color);
    tft.fillRect(x + 2*d, y + hs, d, hs, color);
    tft.fillRect(x + 3*d + hd, y + ts, d, tts, color);
}

void MIcon::draw_person(int x, int y, int color, int bg_color, int size)
{
    int hs = size/2;
    int qs = size/4;
    int r = size/10;
    int d = size/20;
    
    tft.fillCircle(x + hs, y + qs, qs, color);
    tft.fillRoundRect(x, y + hs, size, hs, r, color);
    tft.fillRect(x+r, y + hs + r, d , hs, bg_color);
    tft.fillRect(x+size-r-d, y + hs + r, d, hs, bg_color);
}

void MIcon::draw_sensor(int x, int y, int color, int bg_color, int size)
{
    int r1 = size/2;
    int d= size/12;
    int r2 = r1 - d;
    int r3 = r2 - d;
    int r4 = r3 - d;
    int cx = x + r1;
    int cy = y + r1;
    tft.fillCircle(cx, cy ,r1 , color);
    tft.fillCircle(cx, cy ,r2 , BG_COLOR);
    tft.fillCircle(cx, cy ,r3 , FG_COLOR);
    tft.fillCircle(cx, cy ,r4 , BG_COLOR);
    tft.fillCircle(cx, cy ,d , color);
    //tft.fillCircle(cx+r4-d, cy-r4+d, d + d/2, BG_COLOR);
    tft.fillTriangle(cx-d/2, cy, cx, cy+d/2, cx+r4, cy-r4, color);
    tft.fillTriangle(cx, cy+2*d, x, y+size, x+size, y+size, bg_color);
}

void MIcon::draw_computer(int x, int y, int color, int bg_color, int size)
{
    int h = size/3;
    int b = size - h;
    int r = size/10;
    int c = 2 * r;
    tft.fillRoundRect(x, y, size, b, r, color);
    tft.fillRect(x+r, y+r, size-c, b-c, BG_COLOR);
    tft.fillRoundRect(x+r, y+size-c, size-c, c, r, color);
    tft.fillRect(x+h, y+b, h, r, color);
    tft.drawLine(x+c, y+c, x+b, y+c, FG_COLOR);
    tft.drawLine(x+c, y+c+r, x+b, y+c+r, FG_COLOR);
}

void MIcon::draw_home(int x, int y, int color, int bg_color, int size)
{
    int h = size/2;
    int t = size/3;
    int tt = size - t;
    tft.fillTriangle(x, y+t, x+h, y, x+size, y+t, color);
    tft.fillRect(x, y+t, size, tt, color);
    tft.fillRect(x+h, y+h, t, h, bg_color);
}

void MIcon::draw_calendar(int x, int y, int color, int bg_color, int size)
{
    int f = size/7;
    int r = size/10;
    tft.fillRoundRect(x, y, size, size, r, color);
    tft.fillRect(x, y+r, size, f, FG_COLOR);

    tft.fillRect(x+f, y+3*f, f, f, FG_COLOR);
    tft.fillRect(x+3*f, y+3*f, f, f, FG_COLOR);
    tft.fillRect(x+5*f, y+3*f, f, f, FG_COLOR);

    tft.fillRect(x+f, y+5*f, f, f, FG_COLOR);
    tft.fillRect(x+3*f, y+5*f, f, f, FG_COLOR);
    tft.fillRect(x+5*f, y+5*f, f, f, FG_COLOR);

}

void MIcon::draw_game(int x, int y, int color, int bg_color, int size)
{
    int d1 = size/3;
    int d2 = size/4;
    int r = size/10;
    tft.fillRoundRect(x, y, size, size, r, color);
    tft.fillCircle(x+d1,   y+d2 ,r , FG_COLOR);
    tft.fillCircle(x+2*d1, y+d2 ,r , FG_COLOR);
    tft.fillCircle(x+d1,   y+2*d2 ,r , FG_COLOR);
    tft.fillCircle(x+2*d1, y+2*d2 ,r , FG_COLOR);
    tft.fillCircle(x+d1,   y+3*d2 ,r , FG_COLOR);
    tft.fillCircle(x+2*d1, y+3*d2 ,r , FG_COLOR);
}





// small icons

void MIcon::draw_play(int x, int y, int color, int bg_color, int size)
{
    tft.fillTriangle(x, y, x, y+size, x+size, y+size/2, color);
}

void MIcon::draw_stop(int x, int y, int color, int bg_color, int size)
{
    tft.fillRoundRect(x, y, size, size, size/5, color);
}

void MIcon::draw_forward(int x, int y, int color, int bg_color, int size)
{
    int hs = size/2;
    tft.fillTriangle(x, y, x, y+size, x+hs, y+hs, color);
    tft.fillTriangle(x+hs, y, x+hs, y+size, x+size, y+hs, color);
}

void MIcon::draw_backward(int x, int y, int color, int bg_color, int size)
{
    int hs = size/2;
    tft.fillTriangle(x, y+hs, x+hs, y, x+hs, y+size, color);
    tft.fillTriangle(x+hs, y+hs, x+size, y, x+size, y+size, color);
}

void MIcon::draw_ok(int x, int y, int color, int bg_color, int size)
{
    int d = size/4;
    int ts = size/3;
    int tts = 2*size/3;
    
    tft.fillTriangle(x, y+tts , x+ts, y+size, x+size, y, color);
    tft.fillTriangle(x, y+tts-d , x+ts, y+size-d, x+size-d, y, BG_COLOR);
}

void MIcon::draw_cancel(int x, int y, int color, int bg_color, int size)
{
    int d = size/5;
    int hs = size/2;
    int c_x = x + hs;
    int c_y = y + hs;
    
    tft.fillRoundRect(x, y, size, size, d, color);
    tft.fillTriangle(x, y+d , x, y+size -d, c_x-d , c_y, bg_color);
    tft.fillTriangle(x+d, y , x+size-d, y, c_x, c_y-d, bg_color);
    tft.fillTriangle(c_x+d, c_y , x+size, y+d, x+size , y+size-d, bg_color);
    tft.fillTriangle(c_x, c_y+d , x+d, y+size, x+size-d , y+size, bg_color);
}

void MIcon::draw_checkbox_off(int x, int y, int color, int bg_color, int size)
{
    int d = size/5;
    tft.fillRoundRect(x, y, size, size, d, color);
    tft.fillRect(x+d, y+d, size-2*d, size-2*d, BG_COLOR);
}

void MIcon::draw_checkbox_on(int x, int y, int color, int bg_color, int size)
{
    int a = size/5;
    int b = 2*size/5;
    int c = 3*size/5;
    int d = 4*size/5;
    
    tft.fillRoundRect(x, y, size, size, a, color);
    tft.drawLine(x+a, y+c-1, x+b, y+d-1, FG_COLOR);
    tft.drawLine(x+a, y+c, x+b, y+d, FG_COLOR);
    tft.drawLine(x+a, y+c+1, x+b, y+d+1, FG_COLOR);
    tft.drawLine(x+b, y+d-1, x+d, y+a-1, FG_COLOR);
    tft.drawLine(x+b, y+d, x+d, y+a, FG_COLOR);
    tft.drawLine(x+b, y+d+1, x+d, y+a+1, FG_COLOR);
}

void MIcon::draw_radio_off(int x, int y, int color, int bg_color, int size)
{
    int r1 = size/2;
    int r2 = size/2 - size/5;
    int c = size/2;
    int c_x = x + c;
    int c_y = y + c;
    
    tft.fillCircle(c_x, c_y ,r1 , color);
    tft.fillCircle(c_x, c_y ,r2 , BG_COLOR);
}

void MIcon::draw_radio_on(int x, int y, int color, int bg_color, int size)
{
    int r1 = size/2;
    int r2 = r1 - size/5;
    int r3 = r2 - size/10;
    int c_x = x + r1;
    int c_y = y + r1;
    
    tft.fillCircle(c_x, c_y ,r1 , color);
    tft.fillCircle(c_x, c_y ,r2 , FG_COLOR);
    tft.fillCircle(c_x, c_y ,r3 , color);
}

void MIcon::draw_switch_off(int x, int y, int color, int bg_color, int size)
{
    int r1 = size/2;
    int r2 = r1 - size/5;
    int c_x = x + r1;
    int c_y = y + r1;
    
    tft.fillCircle(c_x, c_y ,r1 , color);
    tft.fillCircle(c_x+size, c_y ,r1 , color);
    tft.fillRect(x+r1, y, size, size+1-size%2, color);
    tft.fillCircle(c_x, c_y ,r2 , FG_COLOR);
}

void MIcon::draw_switch_on(int x, int y, int color, int bg_color, int size)
{
    int r1 = size/2;
    int r2 = size/2 - size/5;
    int c_x = x + r1;
    int c_y = y + r1;
    
    tft.fillCircle(c_x, c_y ,r1 , color);
    tft.fillCircle(c_x+size, c_y ,r1 , color);
    tft.fillRect(x+r1, y, size, size+1-size%2, color);
    tft.fillCircle(c_x+size, c_y ,r2 , FG_COLOR);
}


void MIcon::draw_next(int x, int y, int color, int bg_color, int size)
{
    int hs = size/2;
    int qs = size/4;
    tft.fillTriangle(x, y, x, y+size, x+hs+qs, y+hs, color);
    tft.fillRect(x+hs+qs, y, qs, size, color);
}

void MIcon::draw_previous(int x, int y, int color, int bg_color, int size)
{
    int hs = size/2;
    int qs = size/4;
    tft.fillRect(x, y, qs, size, color);
    tft.fillTriangle(x+qs, y+hs, x+size, y, x+size, y+size, color);
}

void MIcon::draw_save(int x, int y, int color, int bg_color, int size)
{
    int hs = size/2;
    int ts = size/3;
    int tts = 2*size/3;
    tft.fillTriangle(x, y, x+size, y, x+hs, y+hs, color);
    tft.fillRoundRect(x, y+tts, size, ts, size/5, color);
}

void MIcon::draw_load(int x, int y, int color, int bg_color, int size)
{
    int hs = size/2;
    int ts = size/3;
    int tts = 2*size/3;
    tft.fillTriangle(x+hs, y, x, y+hs, x+size, y+hs, color);
    tft.fillRoundRect(x, y+tts, size, ts, size/5, color);
}

void MIcon::draw_right(int x, int y, int color, int bg_color, int size)
{
    tft.fillTriangle(x, y, x, y+size, x+size, y+size/2, color);
}

void MIcon::draw_left(int x, int y, int color, int bg_color, int size)
{
    tft.fillTriangle(x, y+size/2, x+size, y, x+size, y+size, color);
}

void MIcon::draw_up(int x, int y, int color, int bg_color, int size)
{
    tft.fillTriangle(x, y+size, x+size/2, y, x+size, y+size, color);
}

void MIcon::draw_down(int x, int y, int color, int bg_color, int size)
{
    tft.fillTriangle(x, y, x+size/2, y+size, x+size, y, color);
}

void MIcon::draw_arrow_right(int x, int y, int color, int bg_color, int size)
{
    int h = size/2;
    int t = size/3;
    int ct = size - 2*t;
    tft.fillRect(x, y+t, h, ct, color);
    tft.fillTriangle(x+h, y, x+h, y+size, x+size, y+size/2, color);
}

void MIcon::draw_arrow_left(int x, int y, int color, int bg_color, int size)
{
    int h = size/2;
    int t = size/3;
    int ct = size - 2*t;
    tft.fillRect(x+h, y+t, h, ct, color);
    tft.fillTriangle(x, y+size/2, x+h, y, x+h, y+size, color);
}

void MIcon::draw_arrow_up(int x, int y, int color, int bg_color, int size)
{
    int h = size/2;
    int t = size/3;
    int ct = size - 2*t;
    tft.fillRect(x+t, y+h, ct, h, color);
    tft.fillTriangle(x, y+h, x+h, y, x+size, y+h, color);
}

void MIcon::draw_arrow_down(int x, int y, int color, int bg_color, int size)
{
    int h = size/2;
    int t = size/3;
    int ct = size - 2*t;
    tft.fillRect(x+t, y, ct, h, color);
    tft.fillTriangle(x, y+h, x+h, y+size, x+size, y+h, color);
}

void MIcon::draw_minus(int x, int y, int color, int bg_color, int size)
{
    int t = size/3;
    int ct = size - 2*t;
    tft.fillRect(x, y+t, size, ct, color);
}

void MIcon::draw_plus(int x, int y, int color, int bg_color, int size)
{
    int t = size/3;
    int ct = size - 2*t;
    tft.fillRect(x, y+t, size, ct, color);
    tft.fillRect(x+t, y, ct, size, color);
}



