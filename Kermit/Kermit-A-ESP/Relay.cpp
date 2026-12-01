#include <Flags.h>
#include <HostCom.h>
#include "Modules.h"


void Relay::setup()
{
    clear(RELAY_0);
    clear(RELAY_1);
}


void Relay::set(uint8_t relay_nr)
{
    switch (relay_nr) {
    case RELAY_0:
        if(hostcom.send_com(HCOM_COM_SET_RELAY_0))
            Flags::set(rflags, RELAY_0);
        break;
    case RELAY_1:
        if(hostcom.send_com(HCOM_COM_SET_RELAY_1))
            Flags::set(rflags, RELAY_1);
        break;
    default:
        break;
    }
}

void Relay::clear(uint8_t relay_nr)
{
    switch (relay_nr) {
    case RELAY_0:
        if(hostcom.send_com(HCOM_COM_CLEAR_RELAY_0))
            Flags::clear(rflags, RELAY_0);
        break;
    case RELAY_1:
        if(hostcom.send_com(HCOM_COM_CLEAR_RELAY_1))
            Flags::clear(rflags, RELAY_1);
        break;
    default:
        break;
    }
}

bool Relay::get(uint8_t relay_nr)
{
    return Flags::get(rflags, relay_nr);
}

void Relay::sync()
{
    task_state = RELAY_TASK_SYNC_RELAY_0;
}

void Relay::run()
{
    bool ret;
    switch (task_state){

    case RELAY_TASK_SYNC_RELAY_0:
        if (Flags::get(rflags, RELAY_0))
            ret = hostcom.send_com(HCOM_COM_SET_RELAY_0);
        else
            ret =hostcom.send_com(HCOM_COM_CLEAR_RELAY_0);
        if (ret == true) task_state = RELAY_TASK_SYNC_RELAY_1;
        break;
        
    case RELAY_TASK_SYNC_RELAY_1:
        if (Flags::get(rflags, RELAY_1))
            ret = hostcom.send_com(HCOM_COM_SET_RELAY_1);
        else
            ret = hostcom.send_com(HCOM_COM_CLEAR_RELAY_1);
        if (ret == true) task_state = RELAY_TASK_NON;
        break;

    case RELAY_TASK_NON:
    default:
        break;
    }
}
