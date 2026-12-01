//#define DEBUG

#include "Modules.h"

void Hcom::start()
{
    // Hcom communication started!
}

void Hcom::handle_com(uint8_t com)
{
    DEBUGP("Com:");
    DEBUGP_VAR_LN(com);
}


void Hcom::handle_data(uint8_t type, uint8_t *data, uint8_t len)
{
    DEBUGP("Data/");
    DEBUGP_VAR(type);
    DEBUGP(":");
#ifdef DEBUG_PRINT
    for (int i = 0; i < len; ++i){
        char c = data[i];
        DEBUGP_VAR(isprint(c) ? c : '?');
    }
#endif    
    DEBUGP_LN("");
    switch (type){
    case HCOM_DATA_HW_INFO:
    {
        struct hw_info_msg *msg;
        if (len == sizeof(struct hw_info_msg)){
            msg = ((struct hw_info_msg*)data);
            strncpy(sysinfo.version, msg->version, sizeof(sysinfo.version)-1 );
            strncpy(sysinfo.hardware, msg->hardware, sizeof(sysinfo.hardware)-1 );
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    case HCOM_DATA_MEM_INFO:
    {
        struct mem_info_msg *msg;
        if (len == sizeof(struct mem_info_msg)){
            msg = ((struct mem_info_msg*)data);
            meminfo.free_stack = htohs(msg->free_stack);
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    default:
        break;
    }
}
