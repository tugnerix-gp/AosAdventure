#ifndef SCREEN_GAME_H_
#define SCREEN_GAME_H_

#include <MButtonIcon.h>
#include <MScreen.h>
#include <MLabel.h>

class ScreenGame : public MScreen
{
private:
    MLabel l_text;
    MButtonIcon b_menu;
    MLabel l_lotto;
    MButtonIcon b_lotto;
    MLabel l_mbrot;
    MButtonIcon b_mbrot;
    MButtonIcon b_mbrot2;
    void mandelbrot(
        const float xmin,
        const float xmax,
        const float ymin,
        const int xres,
        const int yres
        );
    uint16_t ConvertRGB(uint8_t R, uint8_t G, uint8_t B);
    
public:
    ScreenGame();
    void draw();
    void pressed(int x, int y);
    void released(int x, int y);
    void action(int e);

};



#endif
