#define DEBUG

#include "Application.h"
#include "Rant.h"

Rant rant;

void Rant::setup()
{
    pinMode(RANT_SIG, INPUT);           //no pullup
}


void Rant::run()
{
    uint8_t rant_sig = digitalRead(RANT_SIG);
    if (rant_sig)
        ++one_count;
    else
        ++zero_count;
    bits <<= 1;
    bits |= rant_sig;
    if (bit_count < sizeof (bits))
        ++bit_count;
}

bool Rant::get(uint32_t *buf)
{
    if (bit_count < sizeof (bits)){
        return false;
    }
    *buf = bits;
    bit_count = 0;
    return true;
}

uint32_t Rant::getl_b()
{
    for (;bit_count < sizeof (bits); ++bit_count){
        delay(1);
        uint8_t rant_sig = digitalRead(RANT_SIG);
        bits <<= 1;
        bits |= rant_sig;
    }
    bit_count = 0;
    return bits;
}

uint16_t Rant::gets_b()
{
    for (;bit_count < sizeof (uint16_t); ++bit_count){
        delay(1);
        uint8_t rant_sig = digitalRead(RANT_SIG);
        bits <<= 1;
        bits |= rant_sig;
    }
    bit_count = 0;
    return (uint16_t)bits;
}


