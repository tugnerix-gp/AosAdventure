#include <Flags.h>
#include <HostComBase.h>
#include "Modules.h"


void Relay::setup()
{
}


void Relay::set(uint8_t relay_nr)
{
    if(hcom.push_event(HCOM_EV_RELAY_ON, relay_nr)){
        Flags::set(rflags, relay_nr);
    }
}

void Relay::clear(uint8_t relay_nr)
{
    if(hcom.push_event(HCOM_EV_RELAY_OFF, relay_nr)){
        Flags::clear(rflags, relay_nr);
    }
}

bool Relay::get(uint8_t relay_nr)
{
    return Flags::get(rflags, relay_nr);
}

void Relay::set_state(uint8_t rstate)
{
    rflags = rstate;
}
