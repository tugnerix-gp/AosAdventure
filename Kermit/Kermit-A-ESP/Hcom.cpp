//#define DEBUG

#include <string.h>
#include "Modules.h"



float Hcom::get_pressure_hPa()
{
    return sensor.pressure / 100;
}


// druck_pa: Gemessener Luftdruck vom UNO in Pascal (z. B. 98500.0)
// echte_seehoehe_m: im Browser eingegebene Höhe in Metern (z. B. 360.0)
float Hcom::calc_altitude(float druck_pa, float echte_seehoehe_m) {
  // 101325.0 Pa ist der Standardluftdruck auf Meereshöhe
  float barometrische_hoehe = 44330.0 * (1.0 - pow(druck_pa / 101325.0, 0.1903));
  
  // Differenz berechnen: Positiv = Tiefdruck, Negativ = Hochdruck
  return barometrische_hoehe - echte_seehoehe_m;
}

void Hcom::calc_average()
{
    long sum_light_1 = 0;
    long sum_light_2 = 0;
    long sum_rain = 0;
    long sum_wind = 0;
    int max = (overflow == true) ? INTEGRAL_RANGE : index;
    max_wind = 0;
    overflow = false;
    index = 0;
    for(int i = 0; i < max; ++i)
    {
        sum_light_1 += light_1[i];
        sum_light_2 += light_2[i];
        sum_rain += rain[i];
        sum_wind += wind[i];
        if (wind[i] > max_wind) max_wind = wind[i];
    }
    average_light_1 = sum_light_1 / max;
    average_light_2 = sum_light_2 / max;
    average_rain = sum_rain / max;
    average_wind = sum_wind / max;
}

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
            // Alle Werte vom Sensor alle 10 Sekunden abfragen:
            if (millis() - last_request_time > 10000L){
                state = HCOM_STATE_GET_MEM_INFO;
                last_request_time = millis();
            }
        }
        start = true;
        break;
    case HCOM_STATE_GET_SENSOR_INFO: // Start State
        if (start) last_request_time = millis(); // Merke Start Zeit
        // 10 Sekunden warten und dann erst Sensor Info abfragen(Reset Zeit vom UNO abwarten):
        if (millis() - last_request_time > 10000L){
            if (hostcom.request_com(HCOM_COM_GET_SENSOR_INFO)){
                // Request wurde gesendet
            }
        }
        break;
    case HCOM_STATE_GET_RELAY_STATE:
        if (hostcom.request_com(HCOM_COM_GET_RELAY_STATE)){
            // Request wurde gesendet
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
            case HCOM_EV_RELAY_ON:
                com = (get_param() == 0) ? HCOM_COM_SET_RELAY_0 : HCOM_COM_SET_RELAY_1;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_RELAY_OFF:
                com = (get_param() == 0) ? HCOM_COM_CLEAR_RELAY_0 : HCOM_COM_CLEAR_RELAY_1;
                if (hostcom.request_com(com)){
                }
                break;
            case HCOM_EV_RESET:
                com = HCOM_COM_RESET;
                if (hostcom.request_com(com)){
                    delay(100);
                    error.reset();
                }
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
    case HCOM_DATA_SENSOR_INFO:
    {
        DEBUGP_LN("Sensor info:");
        struct sensor_info_msg *msg;
        if (len == sizeof(struct sensor_info_msg)){
            msg = ((struct sensor_info_msg*)data);
            strncpy(sysinfo.version, msg->version, sizeof(sysinfo.version)-1 );
            strncpy(sysinfo.hardware, msg->hardware, sizeof(sysinfo.hardware)-1 );
            state = HCOM_STATE_GET_RELAY_STATE;
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    case HCOM_DATA_MEM_INFO:
    {
        DEBUGP_LN("Mem info:");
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
            sensor.temperature_1 = htohl(msg->temperature_1);
            sensor.pressure = htohl(msg->pressure);
            sensor.temperature_2 = htohl(msg->temperature_2);
            sensor.humidity = htohl(msg->humidity);
            sensor.light_1 = htohs(msg->light_1);
            sensor.light_2 = htohs(msg->light_2);
            sensor.rain = htohs(msg->rain);
            sensor.wind = htohs(msg->wind);
            light_1[index] = sensor.light_1;
            light_2[index] = sensor.light_2;
            rain[index] = sensor.rain;
            wind[index] = sensor.wind;
            ++index;
            if (index >= INTEGRAL_RANGE){
                index = 0;
                overflow = true;
                DEBUGP_LN("overflow");
            }
            altitude = calc_altitude(sensor.pressure, settings.app.altitude);
            state = HCOM_STATE_IDLE;
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    case HCOM_DATA_RELAY_STATE:
    {
        DEBUGP_LN("Relay state:");
        struct relay_state_msg *msg;
        if (len == sizeof(struct relay_state_msg)){
            msg = ((struct relay_state_msg*)data);
            relay.set_state(msg->state);
            state = HCOM_STATE_IDLE;
        }
        break;
    }
    default:
        break;
    }
}

