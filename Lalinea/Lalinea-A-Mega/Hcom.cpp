//#define DEBUG

#include <Flags.h>
#include "Moduls.h"


void Hcom::setup()
{
}

void Hcom::start()
{
    // Hcom communication started!
    struct hw_info_msg info;
    strncpy (info.version, VERSION_STR, sizeof(info.version)-1 );
    strncpy (info.hardware, BOARD_NAME, sizeof(info.hardware)-1 );
    hostcom.send_data(HCOM_DATA_HW_INFO, (uint8_t*)&info, sizeof(info) );
    Flags::set(hcomflags, HCOM_FLAG_STARTED);
}

void Hcom::run()
{
    if (!Flags::get(hcomflags, HCOM_FLAG_STARTED)) { return; }
    switch (toggle)
    {
    case 0:
    {
        struct sensor_values_msg msg;
        msg.encoder_counter_1 = htohl(encoder.get_counter_1());
        msg.encoder_counter_2 = htohl(encoder.get_counter_2());
        msg.distance = htohs(sonic.get_distance());
        msg.line = line.line_state;
        hostcom.send_data(HCOM_DATA_SENSOR_VALUES, (uint8_t*)&msg, sizeof(msg) );
        // if fail do not try again as we send again in 1 sec
        toggle++;
        break;
    }
    case 1:
    {
        struct mem_info_msg mem;
        mem.free_stack = htohs(panel.freeRam());
        hostcom.send_data(HCOM_DATA_MEM_INFO, (uint8_t*)&mem, sizeof(mem) );
        // if fail do not try again as we send again in 1 sec
        toggle++;
        break;
    }
    case 2:
    {
        if (Flags::get(hcomflags, HCOM_FLAG_COM_GET_SETTINGS)) {
            struct lfr_settings_msg msg;
            appset.lfr_write(&msg);
            if (hostcom.send_data(HCOM_DATA_SETTINGS, (uint8_t*)&msg, sizeof(msg) )){
                // ok
                Flags::clear(hcomflags, HCOM_FLAG_COM_GET_SETTINGS);
                toggle++;
            } else {
                // if fail send again, do not toggle!
            }
        } else {
            toggle++;
        }
        break;
    }
    default:
    {
        toggle++;
        if (toggle >= HCOM_TOGGLE_RANGE) toggle = 0;
        break;
    }
    }
}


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
	settings.eeprom_clear();
	break;
      }
    case HCOM_COM_START_MAN:
      {
	man.start();
	break;
      }
    case HCOM_COM_STOP_MAN:
      {
	man.stop();
	break;
      }
    case HCOM_COM_FORWARD:
      {
	man.control(M_FORWARD);
	break;
      }
    case HCOM_COM_BACKWARD:
      {
	man.control(M_BACKWARD);
	break;
      }
    case HCOM_COM_LEFT:
      {
	man.control(M_LEFT);
	break;
      }
    case HCOM_COM_RIGHT:
      {
	man.control(M_RIGHT);
	break;
      }
    case HCOM_COM_STOP:
      {
	man.control(M_STOP);
	break;
      }
    case HCOM_COM_FORWARD_LEFT:
      {
	man.control(M_FORWARD_LEFT);
	break;
      }
    case HCOM_COM_FORWARD_RIGHT:
      {
	man.control(M_FORWARD_RIGHT);
	break;
      }
    case HCOM_COM_BACKWARD_LEFT:
      {
	man.control(M_BACKWARD_LEFT);
	break;
      }
    case HCOM_COM_BACKWARD_RIGHT:
      {
	man.control(M_BACKWARD_RIGHT);
	break;
      }
    case HCOM_COM_START_LFR:
      {
	follower.start();
	break;
      }
    case HCOM_COM_STOP_LFR:
      {
	follower.stop();
	break;
      }
    case HCOM_COM_GET_SETTINGS:
    {
        Flags::set(hcomflags, HCOM_FLAG_COM_GET_SETTINGS);
        break;
    }
    case HCOM_COM_SAVE_SETTINGS:
    {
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
