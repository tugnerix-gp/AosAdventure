#include <EEPROM.h>
#include <Flags.h>
#include "GRB_Strip.h"
#include "DebugPrint.h"
#include "MaikAP-Rudolf.h"

#ifdef USE_GRB

static void anim_blink_on();

static void anim_blink_off();

static void anim_color_cycle_green_on();

static void anim_color_cycle_blue_on();

static void anim_color_cycle_red_on();

static void anim_color_cycle_green_off();

static void anim_color_cycle_blue_off();

static void anim_color_cycle_red_off();



static GRB_Strip *grb;




static void anim_blink_on()
{
    bool callback_set = false;
    //DEBUGP_LN("grb blink on");
    if (grb->on_mask & RUDOLF_MASK_GREEN) {
        if (callback_set == false && grb->green.get() < RUDOLF_COLOR_MAX) {
            grb->green.set_callback(anim_blink_off);
            callback_set = true;
        }
        grb->green.set(RUDOLF_COLOR_MAX);
    } else {
        if (callback_set == false && grb->green.get() > 0) {
            grb->green.set_callback(anim_blink_off);
            callback_set = true;
        }
        grb->green.set(0);
    }
    if (grb->on_mask & RUDOLF_MASK_BLUE) {
        if (callback_set == false && grb->blue.get() < RUDOLF_COLOR_MAX) {
            callback_set = true;
            grb->blue.set_callback(anim_blink_off);
        }
        grb->blue.set(RUDOLF_COLOR_MAX);
    } else {
        if (callback_set == false && grb->blue.get() > 0) {
            callback_set = true;
            grb->blue.set_callback(anim_blink_off);
        }
        grb->blue.set(0);
    }
    if (grb->on_mask & RUDOLF_MASK_RED) {
        if (callback_set == false && grb->red.get() < RUDOLF_COLOR_MAX) {
            callback_set = true;
            grb->red.set_callback(anim_blink_off);
        }
        grb->red.set(RUDOLF_COLOR_MAX);
    } else {
        if (callback_set == false && grb->red.get() > 0) {
            callback_set = true;
            grb->red.set_callback(anim_blink_off);
        }
        grb->red.set(0);
    }
}

static void anim_blink_off()
{
    bool callback_set = false;
    //DEBUGP_LN("grb blink off");
    if (grb->off_mask & RUDOLF_MASK_RED) {
        if (callback_set == false && grb->red.get() < RUDOLF_COLOR_MAX) {
            callback_set = true;
            grb->red.set_callback(anim_blink_on);
        }
        grb->red.set(RUDOLF_COLOR_MAX);
    } else {
        if (callback_set == false && grb->red.get() > 0) {
            callback_set = true;
            grb->red.set_callback(anim_blink_on);
            grb->red.set(0);
        }
    }
    if (grb->off_mask & RUDOLF_MASK_BLUE) {
        if (callback_set == false && grb->blue.get() < RUDOLF_COLOR_MAX) {
            callback_set = true;
            grb->blue.set_callback(anim_blink_on);
        }
        grb->blue.set(RUDOLF_COLOR_MAX);
    } else {
        if (callback_set == false && grb->blue.get() > 0) {
            callback_set = true;
            grb->blue.set_callback(anim_blink_on);
        }
        grb->blue.set(0);
    }
    if (grb->off_mask & RUDOLF_MASK_GREEN) {
        if (callback_set == false && grb->green.get() < RUDOLF_COLOR_MAX) {
            grb->green.set_callback(anim_blink_on);
            callback_set = true;
        }
        grb->green.set(RUDOLF_COLOR_MAX);
    } else {
        if (callback_set == false && grb->green.get() > 0) {
            grb->green.set_callback(anim_blink_on);
            callback_set = true;
        }
        grb->green.set(0);
    }
}


static void anim_color_cycle_green_on()
{
    grb->green.set(RUDOLF_COLOR_MAX);
    grb->green.set_callback(anim_color_cycle_red_off);
}

static void anim_color_cycle_blue_on()
{
    grb->blue.set(RUDOLF_COLOR_MAX);
    grb->blue.set_callback(anim_color_cycle_green_off);
}

static void anim_color_cycle_red_on()
{
    grb->red.set(RUDOLF_COLOR_MAX);
    grb->red.set_callback(anim_color_cycle_blue_off);
}

static void anim_color_cycle_green_off()
{
    grb->green.set(0);
    grb->green.set_callback(anim_color_cycle_red_on);
}

static void anim_color_cycle_blue_off()
{
    grb->blue.set(0);
    grb->blue.set_callback(anim_color_cycle_green_on);
}

static void anim_color_cycle_red_off()
{
    grb->red.set(0);
    grb->red.set_callback(anim_color_cycle_blue_on);
}

void GRB_Strip::setup(GRB_Strip *g, uint8_t pin_red, uint8_t pin_green, uint8_t pin_blue)
{
    grb = g;
    green.setup(pin_green);
    red.setup(pin_red);
    blue.setup(pin_blue);
}

void GRB_Strip::loop()
{
    unsigned long currentMillis = millis();
    if (animation == GRB_ANIM_RAND) {
        if (currentMillis - anim_rand_previousMillis >= interval * RUDOLF_COLOR_MAX / step) {
            anim_rand_previousMillis = currentMillis;
            green.set(random(RUDOLF_COLOR_SIZE) / (random(3) + 1));
            red.set(random(RUDOLF_COLOR_SIZE) / (random(3) + 1));
            blue.set(random(RUDOLF_COLOR_SIZE) / (random(3) + 1));
        }
    } else {
        green.check_callback();
        red.check_callback();
        blue.check_callback();
    }
    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        green.display(Flags::get(flags, GRB_FLAG_FADE), step);
        red.display(Flags::get(flags, GRB_FLAG_FADE), step);
        blue.display(Flags::get(flags, GRB_FLAG_FADE), step);
    }
}

enum GRB_ANIM GRB_Strip::anim_get()
{
    return animation;
}

void GRB_Strip::anim_color_blink_on()
{
    anim_off();
    animation = GRB_ANIM_BLINK;
    anim_blink_on();
}

void GRB_Strip::anim_color_cycle_on()
{
    anim_off();
    animation = GRB_ANIM_CYCLE;
    red.set(RUDOLF_COLOR_MAX);
    anim_color_cycle_green_on();
}

void GRB_Strip::anim_color_rand_on()
{
    anim_off();
    animation = GRB_ANIM_RAND;
}


void GRB_Strip::anim_off()
{
    animation = GRB_ANIM_OFF;
    green.set(0);
    red.set(0);
    blue.set(0);
    green.set_callback(nullptr);
    red.set_callback(nullptr);
    blue.set_callback(nullptr);
}

void GRB_Strip::set_interval(long interval)
{
    if (interval < 10)
        interval = 10;
    if (interval > 10000)
        interval = 10000;
    this->interval = interval;
}

long GRB_Strip::get_interval()
{
    return interval;
}

void GRB_Strip::set_step(uint8_t step)
{
    this->step = step;
}

uint8_t GRB_Strip::get_step()
{
    return step;
}


void GRB_Strip::set_on_mask(uint8_t mask)
{
    on_mask = mask;
}

uint8_t GRB_Strip::get_on_mask()
{
    return on_mask;
}

void GRB_Strip::set_off_mask(uint8_t mask)
{
    off_mask = mask;
}

uint8_t GRB_Strip::get_off_mask()
{
    return off_mask;;
}

void GRB_Strip::start_anim()
{
    switch (animation) {
    case GRB_ANIM_OFF:
        {
            anim_off();
            green.set(0);
            red.set(0);
            blue.set(0);
            break;
        }
    case GRB_ANIM_BLINK:
        {
            anim_color_blink_on();
            break;
        }
    case GRB_ANIM_CYCLE:
        {
            anim_color_cycle_on();
            break;
        }
    case GRB_ANIM_RAND:
        {
            anim_color_rand_on();
            break;
        }
    default:
        {
            break;
        }
    }
}

#endif
