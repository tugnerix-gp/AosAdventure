#include "PixelStrip.h"

#ifdef USE_PIXEL

#define METER_REFRESH_TIMEOUT (1000L * 60 * 10 / TASK_INTERVAL_PIXEL)  // 10 min

PixelStrip::PixelStrip()
:
    Task(TASK_INTERVAL_PIXEL)
{
}


void PixelStrip::setBrightness()
{
    pixels->setBrightness(rudolf.app.brightness);
}

void  PixelStrip::setup(NeoPixel_t *p, int num_leds)
{
    this->num_leds = num_leds;
    pixels = p;
    pixels->show();            // Turn OFF all pixels ASAP
    setBrightness();
}

void PixelStrip::run()
{
        switch (anim) {
        case PIXEL_ANIM_OFF:
            {
                break;
            }
        case PIXEL_ANIM_RAND:
            {
                rand();
                break;
            }
        case PIXEL_ANIM_SNOW:
            {
                snow.snow(this);
                break;
            }
        case PIXEL_ANIM_STARS:
            {
                snow.stars(this, on_mask, off_mask);
                break;
            }
        case PIXEL_ANIM_THEATER:
            {
                worm.theaterChase(this, pixels->Color(red, green, blue));
                break;
            }
        case PIXEL_ANIM_RAINBOW:
            {
                worm.rainbow(this, step);
                break;
            }
        case PIXEL_ANIM_THEATER_RAINBOW:
            {
                worm.theaterChaseRainbow(this, step);
                break;
            }
        case PIXEL_ANIM_COLORWIPE:
            {
                colorWipe();
                break;
            }
        case PIXEL_ANIM_METER:
            {
                interval_counter++;
                if (interval_counter >= METER_REFRESH_TIMEOUT){
                    set_anim(PIXEL_ANIM_OFF);
                }
                break;
            }
        default:
            {
                break;
            }
        }
        pixels->show();
}

void PixelStrip::rand()
{
    int i;
    for (i = 0; i < num_leds; ++i) {
        uint32_t color = pixels->gamma32(pixels->Color(
                                  random(RUDOLF_COLOR_SIZE) / (random(3) + 1),
                                  random(RUDOLF_COLOR_SIZE) / (random(3) + 1),
                                  random(RUDOLF_COLOR_SIZE) / (random(3) + 1)
                                  ));
        pixels->setPixelColor(i, color);
    }
}

void PixelStrip::colorWipe()
{
    static int i = 0;
    if (i++ < num_leds) {        // For each pixel in strip...
        pixels->setPixelColor(i,
                              pixels->Color(red, green, blue));  //  Set pixel's color (in RAM)
    } else {
        anim = PIXEL_ANIM_OFF;
        i = 0;
    }
}

void PixelStrip::set_interval(long i)
{
    if (i < 10)
        i = 10;
    if (i > 1000)
        i = 1000;
    interval = i;
}

long PixelStrip::get_interval()
{
    return interval;
}

void PixelStrip::set_step(uint8_t step)
{
    this->step = step;
}

uint8_t PixelStrip::get_step()
{
    return step;
}

void PixelStrip::set_green(uint8_t color)
{
    anim = PIXEL_ANIM_OFF;
    green = color;
    pixels->fill(pixels->Color(red, green, blue));
}

uint8_t PixelStrip::get_green()
{
    return green;
}

void PixelStrip::set_red(uint8_t color)
{
    anim = PIXEL_ANIM_OFF;
    red = color;
    pixels->fill(pixels->Color(red, green, blue));
}

uint8_t PixelStrip::get_red()
{
    return red;
}

void PixelStrip::set_blue(uint8_t color)
{
    anim = PIXEL_ANIM_OFF;
    blue = color;
    pixels->fill(pixels->Color(red, green, blue));
}

uint8_t PixelStrip::get_blue()
{
    return blue;
}

void PixelStrip::set_anim(enum PIXEL_ANIM anim)
{
    interval_counter = 0;
    pixels->clear(); 
    this->anim = anim;
}

enum PIXEL_ANIM PixelStrip::get_anim()
{
    return anim;
}

#endif
