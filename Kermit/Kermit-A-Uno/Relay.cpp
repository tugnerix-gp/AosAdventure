#include <Flags.h>
#include "Moduls.h"


void Relay::setup()
{
    pinMode(RELAY_1_PIN, OUTPUT);
    pinMode(RELAY_2_PIN, OUTPUT);

    clear(RELAY_0);
    clear(RELAY_1);
}

void Relay::set(uint8_t relay_nr)
{
    switch (relay_nr) {
    case RELAY_0:
        Flags::set(rflags, RELAY_0);
        digitalWrite(RELAY_1_PIN, LOW);
        break;
    case RELAY_1:
        Flags::set(rflags, RELAY_1);
        digitalWrite(RELAY_2_PIN, LOW);
        break;
    default:
        break;
    }
}

void Relay::clear(uint8_t relay_nr)
{
    switch (relay_nr) {
    case RELAY_0:
        Flags::clear(rflags, RELAY_0);
        digitalWrite(RELAY_1_PIN, HIGH);
        break;
    case RELAY_1:
        Flags::clear(rflags, RELAY_1);
        digitalWrite(RELAY_2_PIN, HIGH);
        break;
    default:
        break;
    }
}

bool Relay::get(uint8_t relay_nr)
{
    return Flags::get(rflags, relay_nr);
}

uint8_t Relay::get_state()
{
    return rflags;
}
