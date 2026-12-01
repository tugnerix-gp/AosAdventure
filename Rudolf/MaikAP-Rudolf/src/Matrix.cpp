
#include <Arduino.h>
#include <EEPROM.h>
#include <MaikAP-Rudolf.h>
#include "Matrix.h"
#include "24_pixel.h"
#include "14_pixel.h"

#ifdef USE_MATRIX

#define ONE_COLOR_EMOJI_COUNT 4
#define SMALL_EMOJI_COUNT 6
#define BIG_EMOJI_COUNT 11

Signal<int> matrixIdleState;

static const uint8_t PROGMEM mono_bmp[ONE_COLOR_EMOJI_COUNT][7] = {
    {                           // 0: checkered
     B10101010,
     B01010101,
     B10101010,
     B01010101,
     B10101010,
     B01010101,
     B10101010,
      },

    {                           // 1: smiley
     B00111100,
     B01111110,
     B11011011,
     B11111111,
     B10111101,
     B01000010,
     B00111100,
      },

    {                           // 2: neutral
     B00111100,
     B01111110,
     B11011011,
     B11111111,
     B10000001,
     B01000010,
     B00111100,
      },

    {                           // 3; frowny
     B00111100,
     B01111110,
     B11011011,
     B11111111,
     B11100111,
     B01011010,
     B00111100,
      },
};


// Fill the screen with multiple levels of white to gauge the quality
void Matrix::display_four_white()
{
    static int toggle = 0;
    int id = 0;
    uint16_t color = matrix->Color(red[id],
                                   green[id],
                                   blue[id]);
    uint16_t bg_color = matrix->Color(bg_red[id],
                                      bg_green[id],
                                      bg_blue[id]);
    matrix->clear();
    if (toggle){
        toggle = 0;
        matrix->drawRect(0, 0, mw, mh, bg_color);
        matrix->drawRect(1, 1, mw - 2, mh - 2, color);
        matrix->drawRect(2, 2, mw - 4, mh - 4, bg_color);
        matrix->fillRect(3, 3, mw - 6, mh - 6, LED_BLACK);
    } else {
        toggle = 1;
        matrix->drawRect(0, 0, mw, mh, color);
        matrix->drawRect(1, 1, mw - 2, mh - 2, bg_color);
        matrix->drawRect(2, 2, mw - 4, mh - 4, color);
        matrix->fillRect(3, 3, mw - 6, mh - 6, LED_BLACK);
    }
}

bool Matrix::display_bitmap(uint8_t bmp_num, uint16_t color)
{
    static int bmx = -8, bmy = 0;

    matrix->clear();
    matrix->drawBitmap(bmx, bmy, mono_bmp[bmp_num], 8, 7, color);
    bmx += 1;
    if (bmx > matrix->width()) {
        bmx = -8;
        return true;
    }
    return false;
}

bool Matrix::display_rgbBitmap()
{
    static int bmx = -14, bmy = -7, x = 0;

    matrix->clear();

    matrix->drawRGBBitmap(bmx, bmy+x%15, (const uint16_t *) bitmap14, 14, 8);
    bmx += 1;
    x += 1;
    if (bmx > matrix->width()) {
        bmx = -14;
        x = 0;
        return true;
    }
    return false;
}



// Scroll within big bitmap so that all if it becomes visible.
// If the bitmap is bigger in one dimension and smaller in the other one, it will
// be both panned and bounced in the appropriate dimensions.
void Matrix::display_panOrBounceBitmap(uint8_t bitmapSize)
{
    // keep integer math, deal with values 16 times too big
    // start by showing upper left of big bitmap or centering if the display is big
    static int16_t xf = max(0, (mw - bitmapSize) / 2) << 4;
    static int16_t yf = max(0, (mh - bitmapSize) / 2) << 4;
    // scroll speed in 1/16th
    int16_t xfc = 3;
    int16_t yfc = 3;
    // scroll down and right by moving upper left corner off screen 
    // more up and left (which means negative numbers)
    static int16_t xfdir = -1;
    static int16_t yfdir = -1;

    static bool updDir = false;

    // Get actual x/y by dividing by 16.
    int16_t x = xf >> 4;
    int16_t y = yf >> 4;

    matrix->clear();
    // pan 24x24 pixmap
    if (bitmapSize == 24)
        matrix->drawRGBBitmap(x, y, (const uint16_t *) bitmap24, bitmapSize, bitmapSize);

    // Only pan if the display size is smaller than the pixmap
    // but not if the difference is too small or it'll look bad.
    if (bitmapSize - mw > 2) {
        xf += xfc * xfdir;
        if (xf >= 0) {
            xfdir = -1;
            updDir = true;
        };
        // we don't go negative past right corner, go back positive
        if (xf <= ((mw - bitmapSize) << 4)) {
            xfdir = 1;
            updDir = true;
        };
    }
    if (bitmapSize - mh > 2) {
        yf += yfc * yfdir;
        // we shouldn't display past left corner, reverse direction.
        if (yf >= mh << 4) {
            yfdir = -1;
            updDir = true;
        };
        if (yf <= ((-bitmapSize) << 4)) {
            yfdir = 1;
            updDir = true;
        };
    }
    // only bounce a pixmap if it's smaller than the display size
    if (mw > bitmapSize) {
        xf += xfc * xfdir;
        // Deal with bouncing off the 'walls'
        if (xf >= (mw - bitmapSize) << 4) {
            xfdir = -1;
            updDir = true;
        };
        if (xf <= 0) {
            xfdir = 1;
            updDir = true;
        };
    }
    if (mh > bitmapSize) {
        yf += yfc * yfdir;
        if (yf >= (mh - bitmapSize) << 4) {
            yfdir = -1;
            updDir = true;
        };
        if (yf <= 0) {
            yfdir = 1;
            updDir = true;
        };
    }

    if (updDir) {
        // Add -1, 0 or 1 but bind result to 1 to 1.
        // Let's take 3 is a minimum speed, otherwise it's too slow.
        xfc = constrain(xfc + random(-1, 2), 3, 16);
        yfc = constrain(xfc + random(-1, 2), 3, 16);
    }
}










Matrix::Matrix(NeoMatrix_t *m, uint8_t w, uint8_t h)
{
    matrix = m;
    mw = w;
    mh = h;
}


void Matrix::setBrightness()
{
    matrix->setBrightness(rudolf.app.brightness);
}

void
Matrix::setup()
{
    matrix->begin();
    matrix->setTextWrap(false);
    setBrightness();
    set_msg("Rudolf");
}

void Matrix::display_time()
{
    uint16_t bg_color = matrix->Color(bg_red[0],
                                      bg_green[0],
                                      bg_blue[0]);
    matrix->fillScreen(bg_color);
    matrix->setCursor(0, 0);
    matrix->print(text);
}

void Matrix::loop()
{
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        switch (state) {
        case MATRIX_STATE_IDLE_INIT:
            state = MATRIX_STATE_IDLE;
            interval = 200;
            local_msg_id = 0;
            set_text_color();
            set_text(msg[local_msg_id]);
            matrixIdleState.fire(0);
            break;
        case MATRIX_STATE_IDLE:
            display_time();
            interval -= 10;
            if (interval <= 10) {
                state = MATRIX_STATE_GRAFIK_INIT;
            }
            break;
        case MATRIX_STATE_GRAFIK_INIT:
        {
            switch (big_emoji_id) {
            case 1:
                bitmap24 = rudolf_24p;
                break;
            case 2:
                bitmap24 = snowflake_24p;
                break;
            case 3:
                bitmap24 = heart_24p;
                break;
            case 4:
                bitmap24 = kermit_24p;
                break;
            case 5:
                bitmap24 = pacman_24p;
                break;
            case 6:
                bitmap24 = ghost_1_24p;
                break;
            case 7:
                bitmap24 = ghost_2_24p;
                break;
            case 8:
                bitmap24 = ghost_3_24p;
                break;
            case 9:
                bitmap24 = oh_24p;
                break;
            case 10:
                bitmap24 = drink_24p;
                break;
            case 11:
                bitmap24 = smiley_24p;
                break;
            case 0:
            default:
                bitmap24 = nullptr;
                state = MATRIX_STATE_TEXT_INIT;
                break;
            }
            if (bitmap24 != nullptr) {
                state = MATRIX_STATE_GRAFIK;
                interval = 20;
                previousMillisGrafik = currentMillis;
            }
            break;
        }
        case MATRIX_STATE_GRAFIK:
            if (currentMillis - previousMillisGrafik >= intervalGrafik) {
                previousMillisGrafik = currentMillis;
                state = MATRIX_STATE_TEXT_INIT;
                interval = tmp_interval;
                big_emoji_id = 0;
            }
            display_panOrBounceBitmap(24);
            break;
        case MATRIX_STATE_TEXT_INIT:
            local_msg_id = 1;
            set_text_color();
            set_text(msg[local_msg_id]);
            interval = tmp_interval;
            state = MATRIX_STATE_TEXT;
            break;
        case MATRIX_STATE_TEXT:
            if (show_text() == true) {
                set_msg("", local_msg_id);
                if (++local_msg_id < MATRIX_MSG_COUNT) {
                    set_text_color();
                    set_text(msg[local_msg_id]);
                } else {
                    local_msg_id = 0;
                    state = MATRIX_STATE_SMILEY_INIT;
                }
            }
            break;
        case MATRIX_STATE_SMILEY_INIT:
            if (one_color_emoji_id == 0) {
                state = MATRIX_STATE_ANIM_INIT;
            } else {
                tmp_interval = interval;
                interval = 100;
                state = MATRIX_STATE_SMILEY;
            }
            break;
        case MATRIX_STATE_SMILEY:
            if (display_bitmap(one_color_emoji_id, matrix->Color(red[8], green[8], blue[8])) == true) {
                state = MATRIX_STATE_ANIM_INIT;
                one_color_emoji_id = 0;
            }
            break;
        case MATRIX_STATE_ANIM_INIT:
        {
            switch (small_emoji_id) {
            case 1:
                bitmap14 = arrow_1_14p;
                break;
            case 2:
                bitmap14 = arrow_2_14p;
                break;
            case 3:
                bitmap14 = arrow_3_14p;
                break;
            case 4:
                bitmap14 = arrow_4_14p;
                break;
            case 5:
                bitmap14 = arrow_5_14p;
                break;
            case 6:
                bitmap14 = three_dots_14p;
                break;
            case 0:
            default:
                bitmap14 = nullptr;
                state = MATRIX_STATE_IDLE_INIT;
                break;
            }
            if (bitmap14 != nullptr) {
                state = MATRIX_STATE_ANIM;
                interval = 100;
            }
            break;
        }
        case MATRIX_STATE_ANIM:
            if (display_rgbBitmap() == true) {
                state = MATRIX_STATE_IDLE_INIT;
                small_emoji_id = 0;
            }
            break;
        default:
            break;
        }
        matrix->show();
    }
}

void Matrix::set_interval(long interval)
{
    if (interval < 10) {
        interval = 10;
    } else if (interval > 1000) {
        interval = 1000;
    }
    tmp_interval = interval;
}

long Matrix::get_interval()
{
    return tmp_interval;
}


bool Matrix::show_text()
{
    uint16_t bg_color = matrix->Color(bg_red[local_msg_id],
                                      bg_green[local_msg_id],
                                      bg_blue[local_msg_id]);
    if (l == 0)
        return true;
    matrix->fillScreen(bg_color);
    matrix->setCursor(x, 0);
    matrix->print(text);
    if (--x < (-l * 6)) {
        x = matrix->width();
        return true;
    }
    return false;
}

void Matrix::set_text(String str)
{
    x = matrix->width();
    l = str.length();
    str.getBytes((unsigned char*)text, sizeof(text) - 1);
}

void Matrix::set_msg(String str)
{
    str.getBytes((unsigned char*)msg[msg_id], sizeof(msg[0]) - 1);
}

void Matrix::set_msg(String str, uint8_t id)
{
    if (id >= MATRIX_MSG_COUNT)
        id = MATRIX_MSG_COUNT - 1;
    str.getBytes((unsigned char*)msg[id], sizeof(msg[0]) - 1);
}


String Matrix::get_msg()
{
    return String(msg[msg_id]);
}

void Matrix::set_msg_id(uint8_t id)
{
    if (id < MATRIX_MSG_COUNT)
        msg_id = id;
    else
        msg_id = MATRIX_MSG_COUNT - 1;
}


uint8_t Matrix::get_msg_id()
{
    return msg_id;
}

void Matrix::set_text_color()
{
    uint16_t color = matrix->Color(red[local_msg_id],
                                   green[local_msg_id],
                                   blue[local_msg_id]);
    uint16_t bg_color = matrix->Color(bg_red[local_msg_id],
                                      bg_green[local_msg_id],
                                      bg_blue[local_msg_id]);
    matrix->setTextColor(color, bg_color);
}

void Matrix::set_green(uint8_t green)
{
    this->green[msg_id] = green;
}

void Matrix::set_red(uint8_t red)
{
    this->red[msg_id] = red;
}

void Matrix::set_blue(uint8_t blue)
{
    this->blue[msg_id] = blue;
}

void Matrix::set_bg_green(uint8_t green)
{
    this->bg_green[msg_id] = green;
}

void Matrix::set_bg_red(uint8_t red)
{
    this->bg_red[msg_id] = red;
}

void Matrix::set_bg_blue(uint8_t blue)
{
    this->bg_blue[msg_id] = blue;
}

uint8_t Matrix::get_green()
{
    return green[msg_id];
}

uint8_t Matrix::get_red()
{
    return red[msg_id];
}

uint8_t Matrix::get_blue()
{
    return blue[msg_id];
}

uint8_t Matrix::get_bg_green()
{
    return bg_green[msg_id];
}

uint8_t Matrix::get_bg_red()
{
    return bg_red[msg_id];
}

uint8_t Matrix::get_bg_blue()
{
    return bg_blue[msg_id];
}


uint8_t Matrix::get_big_emoji_id()
{
    return big_emoji_id;
}

uint8_t Matrix::get_small_emoji_id()
{
    return small_emoji_id;
}

uint8_t Matrix::get_one_color_emoji_id()
{
    return one_color_emoji_id;
}

void Matrix::set_big_emoji_id(uint8_t id)
{
    if (id <= BIG_EMOJI_COUNT)
        big_emoji_id = id;
    else
        big_emoji_id = BIG_EMOJI_COUNT;
}

void Matrix::set_small_emoji_id(uint8_t id)
{
    if (id <= SMALL_EMOJI_COUNT)
        small_emoji_id = id;
    else
        small_emoji_id = SMALL_EMOJI_COUNT;
}

void Matrix::set_one_color_emoji_id(uint8_t id)
{
    if (id <= ONE_COLOR_EMOJI_COUNT)
        one_color_emoji_id = id;
    else
        one_color_emoji_id = ONE_COLOR_EMOJI_COUNT;
}


#endif
