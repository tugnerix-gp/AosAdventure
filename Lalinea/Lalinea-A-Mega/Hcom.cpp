//#define DEBUG

#include <Flags.h>
#include "Moduls.h"

void Hcom::handle_com(uint8_t com)
{
    DEBUGP("Com:");
    DEBUGP_VAR_LN(com);
    switch(com){
    case HCOM_COM_RESET:
        {
            error.reset();
            break;
        }
    case HCOM_COM_EEPROM_CLEAR:
        {
            hostcom.reply_com(HCOM_COM_OK);
            settings.eeprom_clear();
            break;
        }
    case HCOM_COM_START_MAN:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.start();
            break;
        }
    case HCOM_COM_STOP_MAN:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.stop();
            break;
        }
    case HCOM_COM_FORWARD:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_FORWARD);
            break;
        }
    case HCOM_COM_BACKWARD:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_BACKWARD);
            break;
        }
    case HCOM_COM_LEFT:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_LEFT);
            break;
        }
    case HCOM_COM_RIGHT:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_RIGHT);
            break;
        }
    case HCOM_COM_STOP:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_STOP);
            break;
        }
    case HCOM_COM_FORWARD_LEFT:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_FORWARD_LEFT);
            break;
        }
    case HCOM_COM_FORWARD_RIGHT:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_FORWARD_RIGHT);
            break;
        }
    case HCOM_COM_BACKWARD_LEFT:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_BACKWARD_LEFT);
            break;
        }
    case HCOM_COM_BACKWARD_RIGHT:
        {
            hostcom.reply_com(HCOM_COM_OK);
            man.control(M_BACKWARD_RIGHT);
            break;
        }
    case HCOM_COM_START_LFR:
        {
            hostcom.reply_com(HCOM_COM_OK);
            follower.start();
            break;
        }
    case HCOM_COM_STOP_LFR:
        {
            hostcom.reply_com(HCOM_COM_OK);
            follower.stop();
            break;
        }
    case HCOM_COM_GET_HW_INFO:
        {
            // Hcom communication started!
            struct hw_info_msg info;
            strncpy (info.version, VERSION_STR, sizeof(info.version)-1 );
            strncpy (info.hardware, BOARD_NAME, sizeof(info.hardware)-1 );
            hostcom.reply_data(HCOM_DATA_HW_INFO, (uint8_t*)&info, sizeof(info) );
            break;
        }
    case HCOM_COM_GET_SENSOR_VALUES:
        {
            struct sensor_values_msg msg;
            msg.encoder_counter_1 = htohl(encoder.get_counter_1());
            msg.encoder_counter_2 = htohl(encoder.get_counter_2());
            msg.distance = htohs(sonic.get_distance());
            msg.line = line.line_state;
            hostcom.reply_data(HCOM_DATA_SENSOR_VALUES, (uint8_t*)&msg, sizeof(msg) );
            break;
        }
    case HCOM_COM_GET_MEM_INFO:
        {
            struct mem_info_msg mem;
            mem.free_stack = htohs(panel.freeRam());
            hostcom.reply_data(HCOM_DATA_MEM_INFO, (uint8_t*)&mem, sizeof(mem) );
            break;
        }
    case HCOM_COM_GET_SETTINGS:
        {
            struct lfr_settings_msg msg;
            appset.lfr_write(&msg);
            hostcom.reply_data(HCOM_DATA_SETTINGS, (uint8_t*)&msg, sizeof(msg) );
            break;
        }
    case HCOM_COM_SAVE_SETTINGS:
        {
            hostcom.reply_com(HCOM_COM_OK);
            settings.write();
            break;
        }
    default:
      {
	break;
      }
    } // switch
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
    switch(type){
    case HCOM_DATA_SETTINGS:
    {
        if (len == sizeof(struct lfr_settings_msg)){
            appset.lfr_read((struct lfr_settings_msg *)data);
#ifdef DEBUG_PRINT
            appset.lfr_print(&Serial);
#endif
            // Antworten
            struct lfr_settings_msg msg;
            appset.lfr_write(&msg);
            hostcom.reply_data(HCOM_DATA_SETTINGS, (uint8_t*)&msg, sizeof(msg) );
        } else {
            DEBUGP("inval len: ");
            DEBUGP_VAR(len);
            DEBUGP(" size = sizeof(struct lfr_settings_msg)");
            DEBUGP_VAR_LN(len);
        }

        break;
    }
    default:
    {
	break;
    }
    } // switch
}
