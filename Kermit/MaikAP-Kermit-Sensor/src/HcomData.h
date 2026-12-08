#ifndef HCOM_DATA_H_
#define HCOM_DATA_H_


enum HCOM_DATATYPE{
    HCOM_DATA_TXT,
    HCOM_DATA_JSON,
    HCOM_DATA_SENSOR_VALUES,
    HCOM_DATA_SENSOR_INFO,
    HCOM_DATA_MEM_INFO,
    HCOM_DATA_RELAY_STATE,
};

enum HCOM_COMMAND{
    HCOM_COM_NONE = 0,
    HCOM_COM_RESET,
    HCOM_COM_SET_RELAY_0,
    HCOM_COM_CLEAR_RELAY_0,
    HCOM_COM_SET_RELAY_1,
    HCOM_COM_CLEAR_RELAY_1,
    HCOM_COM_GET_SENSOR_VALUES,
    HCOM_COM_GET_SENSOR_INFO,
    HCOM_COM_GET_MEM_INFO,
    HCOM_COM_GET_RELAY_STATE
};

struct __attribute__ ((packed)) sensor_info_msg{
    char version[16];
    char hardware[32];
};

struct sensor_info{
    char version[16];
    char hardware[32];
};

struct __attribute__ ((packed)) mem_info_msg{
    uint16_t free_stack;
};

struct mem_info{
    uint16_t free_stack;
};

struct __attribute__ ((packed)) sensor_values_msg{
    float temperature_1;
    float pressure;
    float temperature_2;
    float humidity;
    int16_t light_1;
    int16_t light_2;
    int16_t rain;
    int16_t wind;
};

struct sensor_values{
    float temperature_1; // Grad C
    float pressure;
    float temperature_2; // Grad C
    float humidity;    // %
    int16_t light_1;   // x/1024
    int16_t light_2;   // x/1024
    int16_t rain;      // x/1024
    int16_t wind;      // x/1024
};

struct __attribute__ ((packed)) relay_state_msg{
    uint8_t state;
};

struct relay_state{
    uint8_t state;
};


#endif
