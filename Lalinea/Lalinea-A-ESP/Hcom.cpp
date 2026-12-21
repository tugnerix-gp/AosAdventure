//#define DEBUG

#include "Modules.h"


void Hcom::setup()
{
}

void Hcom::run()
{
    switch (state)
    {
    case HCOM_STATE_IDLE:
        if (pop_event()) {
            // Event wurde gezogen -> jetzt stehen get_ev() und get_param() bereit!
            state = HCOM_STATE_EXEC_EVENT;
        } else {
            // Alle Werte vom Sensor alle 1 Sekunden abfragen:
            if (millis() - last_request_time > 1000L){
                state = HCOM_STATE_GET_MEM_INFO;
                last_request_time = millis();
            }
        }
        start = true;
        break;
    case HCOM_STATE_GET_HW_INFO: // Start State
        if (start) last_request_time = millis(); // Merke Start Zeit
        // 10 Sekunden warten und dann erst Sensor Info abfragen(Reset Zeit vom UNO abwarten):
        if (millis() - last_request_time > 10000L){
            if (hostcom.request_com(HCOM_COM_GET_HW_INFO)){
                // Request wurde gesendet
            }
        }
        break;
    case HCOM_STATE_GET_MEM_INFO:
        if (hostcom.request_com(HCOM_COM_GET_MEM_INFO)){
            // Request wurde gesendet
        }
        break;
    case HCOM_STATE_GET_SENSOR_VALUES:
        if (hostcom.request_com(HCOM_COM_GET_SENSOR_VALUES)){
            // Request wurde gesendet
        }
        break;
    case HCOM_STATE_EXEC_EVENT:
        {
            uint8_t com = 0;
        
            switch (get_ev()) {
            case HCOM_EV_RESET:
                com = HCOM_COM_RESET;
                if (hostcom.request_com(com)){
                    delay(100);
                    error.reset();
                }
                break;
            case HCOM_EV_EEPROM_CLEAR:
                com = HCOM_COM_EEPROM_CLEAR;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_START_LFR:
                com = HCOM_COM_START_LFR;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_STOP_LFR:
                com = HCOM_COM_STOP_LFR;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_START_MAN:
                com = HCOM_COM_START_MAN;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_STOP_MAN:
                com = HCOM_COM_STOP_MAN;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_FORWARD:
                com = HCOM_COM_FORWARD;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_BACKWARD:
                com = HCOM_COM_BACKWARD;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_LEFT:
                com = HCOM_COM_LEFT;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_RIGHT:
                com = HCOM_COM_RIGHT;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_STOP:
                com = HCOM_COM_STOP;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_FORWARD_LEFT:
                com = HCOM_COM_FORWARD_LEFT;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_FORWARD_RIGHT:
                com = HCOM_COM_FORWARD_RIGHT;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_BACKWARD_LEFT:
                com = HCOM_COM_BACKWARD_LEFT;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_BACKWARD_RIGHT:
                com = HCOM_COM_BACKWARD_RIGHT;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_GET_LFR_SETTINGS:
                com = HCOM_COM_GET_SETTINGS;
                if (hostcom.request_com(com)){
                    // Antwort notwendig!
                }
                break;
            case HCOM_EV_PUT_LFR_SETTINGS:
                {
                    struct lfr_settings_msg msg;
                    appset.lfr_write(&msg);
                    com = HCOM_DATA_SETTINGS;
                    if (hostcom.request_data(HCOM_DATA_SETTINGS, (uint8_t*)&msg, sizeof(msg))){
                        // Antwort notwendig
                    }
                    break;
                }
            case HCOM_EV_SAVE_LFR_SETTINGS:
                com = HCOM_COM_SAVE_SETTINGS;
                if (hostcom.request_com(com)){
                }
                break;
            default:
                break;
            }
        }
        break;
    default:
        state = HCOM_STATE_IDLE;
        break;
    }
}


void Hcom::handle_com(uint8_t com)
{
    DEBUGP("Com:");
    DEBUGP_VAR_LN(com);
    switch (com) {
    case HCOM_COM_OK:
        state = HCOM_STATE_IDLE;
        break;
    default:
        // ungueltiges Kommando empfangen ?
        break;
    }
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
            state = HCOM_STATE_IDLE;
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
            state = HCOM_STATE_GET_SENSOR_VALUES;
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
            state = HCOM_STATE_IDLE;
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
            state = HCOM_STATE_IDLE;
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    default:
        break;
    }
}
