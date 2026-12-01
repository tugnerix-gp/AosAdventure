#include <Flags.h>
#include "Modules.h"


void
 Relay::setup()
{
    pinMode(RELAY_0_PIN, OUTPUT);

    clear(RELAY_0);
}

void Relay::set(uint8_t relay_nr)
{
    switch (relay_nr) {
    case RELAY_0:
        Flags::set(rflags, RELAY_0);
        digitalWrite(RELAY_0_PIN, LOW);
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
        digitalWrite(RELAY_0_PIN, HIGH);
        break;
    default:
        break;
    }
}

bool Relay::get(uint8_t relay_nr)
{
    return Flags::get(rflags, relay_nr);
}
