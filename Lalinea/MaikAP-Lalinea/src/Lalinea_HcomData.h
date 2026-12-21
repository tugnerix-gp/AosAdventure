#ifndef LALINEA_HCOM_DATA_H_
#define LALINEA_HCOM_DATA_H_

#include <MaikOS.h>

#define HCOM_BAUD_RATE SOFT_BAUD_RATE

enum HCOM_DATATYPE{
    HCOM_DATA_TYP_TXT,
    HCOM_DATA_TYP_JSON,
    HCOM_DATA_SENSOR_VALUES,
    HCOM_DATA_HW_INFO,
    HCOM_DATA_MEM_INFO,
    HCOM_DATA_SETTINGS
};

enum HCOM_COMMAND{
    HCOM_COM_RESET = 0,
    HCOM_COM_EEPROM_CLEAR,
    HCOM_COM_START_MAN,
    HCOM_COM_STOP_MAN,
    HCOM_COM_FORWARD,
    HCOM_COM_BACKWARD,
    HCOM_COM_LEFT,
    HCOM_COM_RIGHT,
    HCOM_COM_STOP,
    HCOM_COM_FORWARD_LEFT,
    HCOM_COM_FORWARD_RIGHT,
    HCOM_COM_BACKWARD_LEFT,
    HCOM_COM_BACKWARD_RIGHT,
    HCOM_COM_START_LFR,
    HCOM_COM_STOP_LFR,
    HCOM_COM_GET_SETTINGS,
    HCOM_COM_SAVE_SETTINGS,
    HCOM_COM_GET_HW_INFO,
    HCOM_COM_GET_MEM_INFO,
    HCOM_COM_GET_SENSOR_VALUES,
    HCOM_COM_OK
};

struct __attribute__ ((packed)) hw_info_msg{
    char version[16];
    char hardware[32];
};

struct hw_info{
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
    uint32_t encoder_counter_1;
    uint32_t encoder_counter_2;
    uint16_t distance;
    uint8_t line;
};

struct sensor_values{
    uint32_t encoder_counter_1;
    uint32_t encoder_counter_2;
    uint16_t distance;     // cm
    uint8_t line;          // State
};

struct __attribute__ ((packed)) lfr_settings_msg{
    int16_t man_speed;
    int16_t lfr_speed;
    uint8_t Kp;
    uint8_t Ki;
    uint8_t Kd;
    int8_t servo_corr;
};

struct lfr_settings{
    int16_t man_speed;
    int16_t lfr_speed;
    uint8_t Kp;
    uint8_t Ki;
    uint8_t Kd;
    int8_t servo_corr;
};

#endif
