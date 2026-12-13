//#define DEBUG

#include <MGui.h>
#include <MGrafics.h>
#include "Screen_game.h"
#include "Modules.h"
#include "Lotto.h"
#include "Rant.h"

enum SCREEN_HOME_EVENT{
    EV_B_MENU_PRESSED,
    EV_B_MENU_RELEASED,
    EV_B_LOTTO_PRESSED,
    EV_B_LOTTO_RELEASED,
    EV_B_MBROT_PRESSED,
    EV_B_MBROT_RELEASED,
    EV_B_MBROT2_PRESSED,
    EV_B_MBROT2_RELEASED
};

ScreenGame::ScreenGame()
    :
    l_text(40, 4, BLUE, BG_COLOR, 10, 3), 
    b_menu(240+8, 8, YELLOW, 64, 64, MIcon::draw_menu, this,
           EV_B_MENU_PRESSED, EV_B_MENU_RELEASED),
    l_lotto(4,80+4, CYAN, BG_COLOR, 10, 3), 
    b_lotto(160+4, 80+4, GREEN, 32, 32, MIcon::draw_play, this,
            EV_B_LOTTO_PRESSED, EV_B_LOTTO_RELEASED),
    l_mbrot(4,240+4, CYAN, BG_COLOR, 10, 3), 
    b_mbrot(160+4, 240+4, GREEN, 32, 32, MIcon::draw_play, this,
            EV_B_MBROT_PRESSED, EV_B_MBROT_RELEASED),
    b_mbrot2(200+4, 240+4, GREEN, 32, 32, MIcon::draw_next, this,
           EV_B_MBROT2_PRESSED, EV_B_MBROT2_RELEASED)
{
    l_text.set_text(F("Game"));
    l_lotto.set_text(F("Lotto"));
    l_mbrot.set_text(F("MBrot"));
}

void ScreenGame::draw()
{
    MIcon::draw_game(4, 4, BLUE, BG_COLOR, 32);
    l_text.draw();
    b_menu.draw();
    l_lotto.draw();
    b_lotto.draw();
    l_mbrot.draw();
    b_mbrot.draw();
    b_mbrot2.draw();
}

void ScreenGame::pressed(int x, int y)
{
    b_menu.pressed(x, y);
    b_lotto.pressed(x, y);
    b_mbrot.pressed(x, y);
    b_mbrot2.pressed(x, y);
}

void ScreenGame::released(int x, int y)
{
    b_menu.released(x, y);
    b_lotto.released(x, y);
    b_mbrot.released(x, y);
    b_mbrot2.released(x, y);
}

void ScreenGame::action(int e)
{
    DEBUGP("Screen Game Action: ");
    DEBUGP_VAR_LN(e);
    switch(e)
    {
    case EV_B_MENU_PRESSED:
        DEBUGP_LN("B Menu pressed");
        break;
    case EV_B_MENU_RELEASED:
        DEBUGP_LN("B Menu released");
        mgui.set_screen(&screen_menu);
        break;
    case EV_B_LOTTO_PRESSED:
        DEBUGP_LN("B Lotto pressed");
        break;
    case EV_B_LOTTO_RELEASED:
    {
        DEBUGP_LN("B Lotto released");
        Lotto *lotto = new Lotto();
        if (lotto){
            for (int i = 0; i < LOTTO_TIPP_SIZE; ++i){
                MGrafics::lotto_kugel(35+(50*i), 180, BLUE, lotto->tipp[i], WHITE);
            }
            delete lotto;
        }
    }
        break;
    case EV_B_MBROT_PRESSED:
        DEBUGP_LN("B MBrot pressed");
        break;
    case EV_B_MBROT_RELEASED:
        DEBUGP_LN("B MBrot released");
        mandelbrot(-2.0, 2.0, -2.0, 480, 320);
        delay(1000);
        draw();
        break;
    case EV_B_MBROT2_PRESSED:
        DEBUGP_LN("B MBrot2 pressed");
        break;
    case EV_B_MBROT2_RELEASED:
        DEBUGP_LN("B MBrot2 released");
        mandelbrot(0.27085, 0.27100, 0.004640, 480, 320);
        delay(1000);
        draw();
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}


void ScreenGame::mandelbrot(
    const float xmin,
    const float xmax,
    const float ymin,
    const int xres,
    const int yres
    )
{
  const float ymax = ymin + ((xmax - xmin) * yres) / xres;
  const int16_t maxiter = 255;

  /*print parameters*/
  DEBUGP("Mandelbrot:\nxmin = ");
  DEBUGP_VAR(xmin);
  DEBUGP("\nxmax = ");
  DEBUGP_VAR(xmax);
  DEBUGP("\nymin = ");
  DEBUGP_VAR(ymin);
  DEBUGP("\nymax = ");
  DEBUGP_VAR(ymax);
  DEBUGP("\nxres = ");
  DEBUGP_VAR(xres);
  DEBUGP("\nyres = ");
  DEBUGP_VAR_LN(yres);


  
  /* Precompute pixel width and height. */
  float dx=(xmax-xmin)/xres;
  float dy=(ymax-ymin)/yres;

  float x, y; /* Coordinates of the current point in the complex plane. */
  //float u, v; /* Coordinates of the iterated point. */
  int i,j; /* Pixel counters */
  int k; /* Iteration counter */
  for (j = 0; j < yres; j++) {
    y = ymax - j * dy;
    for(i = 0; i < xres; i++) {
      float u = 0.0;
      float v= 0.0;
      float u2 = u * u;
      float v2 = v*v;
      x = xmin + i * dx;
      /* iterate the point */
      for (k = 1; k < maxiter && (u2 + v2 < 4.0); k++) {
            v = 2 * u * v + y;
            u = u2 - v2 + x;
            u2 = u * u;
            v2 = v * v;
      };
      /* compute  pixel color and write it to file */
      if (k >= maxiter) {
          /* interior */
          tft.drawPixel(j, i, BLACK); // draw black pixel
      }
      else {
        /* exterior */
        unsigned char color[3];
        color[0] = (k << 3)+63;
        color[1] = (k << 2)+31;
        color[2] = (k << 1);
        tft.drawPixel(j, i, ConvertRGB(color[2], color[1], color[0])); // draw color pixel
      };
      MOS_WDT_RESET();
    }
  }
}


uint16_t ScreenGame::ConvertRGB(uint8_t R, uint8_t G, uint8_t B)
{
  return ( ((R & 0xF8) << 8) | ((G & 0xFC) << 3) | (B >> 3) );
}
