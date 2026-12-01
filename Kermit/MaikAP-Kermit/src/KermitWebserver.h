#ifndef KERMIT_WEBSERVER_H_
#define KERMIT_WEBSERVER_H_

#include <KermitAppSettings.h>

enum GRAPH_SELECT {
    TEMPERATURE1,
    PRESSURE,
    ALTITUDE,
    HUMIDITY,
    TEMPERATURE2,
    LIGHT1,
    LIGHT2,
    RAIN,
    WIND
};

enum GRAPH_READ_STATE {
    RD_STATE_NONE,
    RD_STATE_HOUR,
    RD_STATE_MINUTE,
    RD_STATE_T1_INT,
    RD_STATE_T1_DEC,
    RD_STATE_P_INT,
    RD_STATE_P_DEC,
    RD_STATE_ALT_INT,
    RD_STATE_ALT_DEC,
    RD_STATE_HUM_INT,
    RD_STATE_HUM_DEC,
    RD_STATE_T2_INT,
    RD_STATE_T2_DEC,
    RD_STATE_LIGHT1,
    RD_STATE_LIGHT2,
    RD_STATE_RAIN,
    RD_STATE_WIND
};



class KermitWebserver
{
private:
    void sensor_to_html(Print & s, const char *name, const char *value, const char *unit);
    
public:

    enum GRAPH_SELECT graph_sel = TEMPERATURE1;
    unsigned int graph_year = 2000;
    uint8_t graph_month = 1;
    uint8_t graph_day = 1;

    void print_info(
        Print &client,
        const char *temperature_1,
        const char *pressure,
        const char *altitude,
        const char *temperature_2,
        const char *humidity,
        const char *light_1
        );
    void print_info_ext(
        Print &client,
        const char *light_2,
        const char *rain,
        const char *wind
        );
    void print_info_end(Print &client);
    void print_panel(Print &client);
    void print_relay0(Print &client, bool relay0);
    void print_relay1(Print &client, bool relay1);
    void print_panel_end(Print &client);
    void print_application(Print &client, AppSettings &app);
    void print_graph(Print &client, bool ext);

    bool handle_graph(String &param, String &value, bool ext);
    bool handle_application(String &param, String &value, AppSettings &app);
};

#endif
