#define DEBUG

#include <string.h>
#include "Moduls.h"

void Hcom::setup()
{
}

void Hcom::run()
{
    switch (toggle++)
    {
    case 0:
    {
        struct sensor_values_msg values;
        values.temperature_1 = htohl(barometer.get_temperature());
        values.pressure = htohl(barometer.get_pressure());
        values.temperature_2 = htohl(humidity.get_temperature());
        values.humidity = htohl(humidity.get_humidity());
        values.light_1 = htohs(analogRead(LIGHT_SENSOR_1));
        values.light_2 = htohs(analogRead(LIGHT_SENSOR_2));
        values.rain = htohs(analogRead(RAIN_SENSOR_1));
        values.wind = htohs(analogRead(WIND_SENSOR_1));
        hostcom.send_data(HCOM_DATA_SENSOR_VALUES, (uint8_t*)&values, sizeof(values) );
        // if fail do not try again as we send again in 1 sec
        break;
    }
    case 1:
    {
        struct mem_info_msg mem;
        mem.free_stack = panel.freeRam();
        hostcom.send_data(HCOM_DATA_MEM_INFO, (uint8_t*)&mem, sizeof(mem) );
        break;
    }
    default:
    {
        if (toggle >= HCOM_TOGGLE_RANGE) toggle = 0;
        break;
    }
    }
}

void Hcom::start()
{
    struct sensor_info_msg info;
    strncpy (info.version, VERSION_STR, sizeof(info.version)-1 );
    strncpy (info.hardware, BOARD_NAME, sizeof(info.hardware)-1 );
    hostcom.send_data(HCOM_DATA_SENSOR_INFO, (uint8_t*)&info, sizeof(info) );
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
    case HCOM_COM_SET_RELAY_0:
      {
          relay.set(RELAY_0);  
          break;
      }
    case HCOM_COM_CLEAR_RELAY_0:
      {
          relay.clear(RELAY_0);  
          break;
      }
    case HCOM_COM_SET_RELAY_1:
      {
          relay.set(RELAY_1);  
          break;
      }
    case HCOM_COM_CLEAR_RELAY_1:
      {
          relay.clear(RELAY_1);  
          break;
      }
    case HCOM_COM_GET_RELAY_STATE:
      {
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
}
