#ifndef ROBBI_HCOM_DATA_H_
#define ROBBI_HCOM_DATA_H_


enum HCOM_DATATYPE{
    HCOM_DATA_TYP_TXT,
    HCOM_DATA_TYP_JSON,
    HCOM_DATA_HW_INFO,
    HCOM_DATA_MEM_INFO,
    HCOM_DATA_SETTINGS,
    HCOM_DATA_ARM_POSITION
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
    HCOM_COM_START_ROBOT,
    HCOM_COM_STOP_ROBOT,
    HCOM_COM_GET_SETTINGS,
    HCOM_COM_SAVE_SETTINGS,
    HCOM_COM_GET_HW_INFO,
    HCOM_COM_GET_MEM_INFO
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

struct __attribute__ ((packed)) arm_position_msg{
    int16_t x;
    int16_t y;
    int16_t z;
};

struct arm_position{
    int16_t x;
    int16_t y;
    int16_t z;
};

struct __attribute__ ((packed)) robbi_settings_msg{
    int16_t man_speed;
    int8_t servo_corr;
};

struct robbi_settings{
    int16_t man_speed;
    int8_t servo_corr;
};

#endif
