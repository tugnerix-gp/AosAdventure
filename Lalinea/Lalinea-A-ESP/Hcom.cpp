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
    case HCOM_DATA_SENSOR_VALUES:
    {
        DEBUGP_LN("Sensor values:");
        struct sensor_values_msg *msg;
        if (len == sizeof(struct sensor_values_msg)){
            msg = ((struct sensor_values_msg*)data);
            sensor.encoder_counter_1 = htohl(msg->encoder_counter_1);
            sensor.encoder_counter_2 = htohl(msg->encoder_counter_2);
            sensor.distance = htohs(msg->distance);
            sensor.line = msg->line; // nur 1 byte
            DEBUGP("Distance = ");
            DEBUGP_VAR_LN(sensor.distance);
            DEBUGP("Line = ");
            DEBUGP_VAR_LN(sensor.line);
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    case HCOM_DATA_SETTINGS:
    {
        if (len == sizeof(struct lfr_settings_msg)){
            appset.lfr_read((struct lfr_settings_msg*)data);
#ifdef DEBUG_PRINT
            appset.lfr_print(&Serial);
#endif            
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    default:
        break;
    }
}

void Hcom::put_lfr_settings()
{
    struct lfr_settings_msg msg;
    appset.lfr_write(&msg);
    if (!hostcom.send_data(HCOM_DATA_SETTINGS, (uint8_t*)&msg, sizeof(msg))){
        LOGP_LN("Send HCOM_DATA_SETTINGS failed!");
    }
}
