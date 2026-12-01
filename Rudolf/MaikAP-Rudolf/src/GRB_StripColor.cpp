#include "GRB_StripColor.h"
#include "MaikAP-Rudolf.h"

void
 GRB_StripColor::setup(uint8_t pin)
{
    this->pin = pin;

    pinMode(pin, OUTPUT);
}

void GRB_StripColor::display(bool fade, uint8_t step)
{
    if (ist != soll) {
        has_been_written = true;
        if (fade == true) {
            if (ist < soll - step) {
                ist += step;
            } else if (ist > soll + step) {
                ist -= step;
            } else {
                ist = soll;
            }
        } else {
            ist = soll;
        }
        analogWrite(pin, ist * rudolf.app.brightness / 255);
    }
}

void GRB_StripColor::check_callback()
{
    if (ist == soll) {
        if (has_been_written == true) {
            has_been_written = false;
            if (callback != nullptr) {
                callback_is_set = false;
                callback();
                if (callback_is_set == false) {
                    callback = nullptr;
                }
            }
        }
    }
}

void GRB_StripColor::set(uint8_t color)
{
    soll = color;
}

uint8_t GRB_StripColor::get()
{
    return soll;
}

void GRB_StripColor::set_callback(void (*f)(void))
{
    callback = f;
    callback_is_set = true;
}
