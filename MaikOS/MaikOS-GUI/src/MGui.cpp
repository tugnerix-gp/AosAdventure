#define DEBUG

#include "MGui.h"

#ifdef LIB_ADAFRUIT_TFTLCD
//Adafruit_TFTLCD tft(LCD_CS, LCD_CD, LCD_WR, LCD_RD, LCD_RESET);
// If using the shield, all control and data lines are fixed, and
// a simpler declaration can optionally be used:
Adafruit_TFTLCD tft;
#endif

#ifdef LIB_MCUFRIEND_KBV
MCUFRIEND_kbv tft;
#endif




// For better pressure precision, we need to know the resistance
// between X+ and X- Use any multimeter to read it
// For the one we're using, its 300 ohms across the X plate
TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

void MGui::setup()
{
#ifdef TOUCH_SCREEN_28_TFTLCD_ELEGOO_HSD028309
    DEBUGP_LN("28_TFTLCD_ELEGOO_HSD028309");
#endif
#ifdef TOUCH_SCREEN_35_TFTLCD_HSD035577A7
    DEBUGP_LN("35_TFTLCD_HSD035577A7");
#endif
#ifdef TOUCH_SCREEN_35_TFTLCD_EM3637_01
    DEBUGP_LN("35_TFTLCD_EM3637_01");
#endif
    pinMode(XM, OUTPUT);
    pinMode(YP, OUTPUT);

    tft.reset();

    uint16_t identifier = tft.readID();
    LOGP("LCD driver chip id: ");
    LOGP_FMT_LN(identifier, HEX);

    if(identifier == 0x9341) {
        LOGP_LN("ILI 9341 LCD driver");
    } else if(identifier == 0x9486) {
        LOGP_LN("ILI 9486 LCD driver");
    } else {
        LOGP("Unknown LCD driver!");
        return;
    }
            

    tft.begin(identifier);

    LOGP("TFT size: ");
    LOGP_VAR(tft.width());
    LOGP("x");
    LOGP_VAR_LN(tft.height());

#ifdef LANDSCAPE
    DEBUGP_LN("Landscape");
    display_size_x = tft.height();
    display_size_y = tft.width();
#else
    DEBUGP_LN("Portrait");
    display_size_x = tft.width();
    display_size_y = tft.height();
#endif

    touch_size_x = display_size_x/8;
    touch_size_y = display_size_y/8;

    int rotation = 0;
#ifdef LANDSCAPE
    rotation += 1;
#endif
#ifdef REVERSE
    DEBUGP_LN("Reverse");
    rotation += 2;
#endif
    
    tft.setRotation(rotation); // 0 - 3
}

void MGui::loop()
{
    Task::loop();
    if (screen && screensaver_timeout) {
        screen->loop();
    }
}

void MGui::run()
{
    p = ts.getPoint();

    // if sharing pins, you'll need to fix the directions of the touchscreen pins
    //pinMode(XP, OUTPUT);
    pinMode(XM, OUTPUT);
    pinMode(YP, OUTPUT);
    //pinMode(YM, OUTPUT);  
    
    // we have to check for MINPRESSURE and MAXPRESSURE!
    // as there occour high pressure values without pressing
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE){
        if (!pressed && threshhold >= TASK_ACTION_THRESHHOLD){
            if (!screensaver_timeout){
                if (screen) screen->draw();
                threshhold = 0;
                screensaver_timeout = SCREENSAVER_TIMEOUT;
                // turn on backlight not supported by display shield :(
                return;
            }
            int val_x = p.x - TS_MIN_X;
            int val_y = p.y - TS_MIN_Y;
            if (val_x < 0) val_x = 0;
            if (val_y < 0) val_y = 0;
            touch_pos_x = touch_size_x * val_x / touch_max_x;
            touch_pos_y = touch_size_y * val_y / touch_max_y;
#ifdef TOUCH_SCREEN_REVERSE_X
            if (display_size_x > touch_pos_x)
                touch_pos_x = display_size_x - touch_pos_x;
            else
                touch_pos_x = 0;
#endif
#ifdef TOUCH_SCREEN_REVERSE_Y
            if (display_size_y > touch_pos_y)
                touch_pos_y = display_size_y - touch_pos_y;
            else
                touch_pos_y = 0;
#endif            
            DEBUGP("Pressed: ");
            DEBUGP_VAR(touch_pos_x);
            DEBUGP("x");
            DEBUGP_VAR(touch_pos_y);
            DEBUGP(" / ");
            DEBUGP_VAR_LN(p.z);
            if (screen) screen->pressed(touch_pos_x, touch_pos_y);
            pressed = true;
            threshhold = 0;
            screensaver_timeout = SCREENSAVER_TIMEOUT;
        }
    } else {
        if (pressed && threshhold >= TASK_ACTION_THRESHHOLD){
            DEBUGP("Released: ");
            DEBUGP_VAR(touch_pos_x);
            DEBUGP("x");
            DEBUGP_VAR(touch_pos_y);
            DEBUGP(" / ");
            DEBUGP_VAR_LN(p.z);
            if (screen) screen->released(touch_pos_x, touch_pos_y);
            pressed = false;
            threshhold = 0;
        }
    }
    if (threshhold < TASK_ACTION_THRESHHOLD) threshhold++;
    if (screensaver_timeout)
        screensaver_timeout--;
    else {
        tft.fillScreen(BG_COLOR);
        // turn off backlight not supported by display shield :(
    }
}


void MGui::set_screen(MScreen *screen)
{
    if (screen){
        tft.fillScreen(BG_COLOR);
        this->screen=screen;
        screen->draw();
    } else {
        MOS_ERROR(E_NUM_NULL);
    }
}

void MGui::update(MScreen *screen)
{
    if (screen && screensaver_timeout){
        if (this->screen == screen){
            screen->draw();
        }
    }
}
