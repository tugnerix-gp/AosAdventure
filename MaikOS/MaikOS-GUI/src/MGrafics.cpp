#include <math.h>
#include "MGui.h"
#include "MLabel.h"
#include "MGrafics.h"

void MGrafics::lotto_kugel(int mx, int my, int color, uint8_t lotto_zahl, int z_color)
{
    MLabel l_zahl1(mx-16, my-10, z_color, color, 2, 3); 
    l_zahl1.set_text(String(lotto_zahl));
    tft.fillCircle(mx, my, 25, color);
    l_zahl1.draw();
}

void MGrafics::clock_ring(float mx, float my, int radius, int color)
{
    tft.fillCircle(mx, my, radius, color);
    for (int h = 0; h < 12; ++h){
        float rad = DEG_TO_RAD*30*(12-h);
        float x = sin(rad)*(radius-2);
        float y = cos(rad)*(radius-2);
        float ox = y/20;
        float oy = x/20;
        tft.fillTriangle(mx, my, mx-x-ox, my-y+oy, mx-x+ox, my-y-oy, BLACK);
    }
}

void MGrafics::clock_pointers(float mx, float my, int radius, int color,
                              int h, int m, int s)
{
    tft.fillCircle(mx, my, radius, color);
    tft.fillCircle(mx, my, 5, BLACK);
    float rad = DEG_TO_RAD*(30*(12-h)-m/2);
    float x = sin(rad)*(radius-12);
    float y = cos(rad)*(radius-12);
    float ox = y/10;
    float oy = x/10;
    tft.fillTriangle(mx, my, mx-x-ox, my-y+oy, mx-x+ox, my-y-oy, BLACK);
    rad = DEG_TO_RAD*6*(60-m);
    x = sin(rad)*(radius-4);
    y = cos(rad)*(radius-4);
    ox = y/25;
    oy = x/25;
    tft.fillTriangle(mx, my, mx-x-ox, my-y+oy, mx-x+ox, my-y-oy, BLACK);
    rad = DEG_TO_RAD*6*(60-s);
    x = sin(rad)*(radius-4);
    y = cos(rad)*(radius-4);
    ox = y/25;
    oy = x/25;
    tft.fillTriangle(mx, my, mx-x-ox, my-y+oy, mx-x+ox, my-y-oy, RED);
}
