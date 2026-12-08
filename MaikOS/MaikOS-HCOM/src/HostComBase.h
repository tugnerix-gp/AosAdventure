#ifndef HOSTCOM_BASE_H_
#define HOSTCOM_BASE_H_

#include <Arduino.h>
#include <Task.h>
#include "HcomHandler.h"

#define HCOM_START_BYTE   0xA5
#define HCOM_MAX_PAYLOAD  64
#define HCOM_BUF_SIZE     (HCOM_MAX_PAYLOAD + 8)

enum HCOM_MSG_TYPE {
    HCOM_COM  = 1,
    HCOM_DATA = 2
};

class HostComBase : public Task
{
protected:
    Stream *serial;
    HcomHandler *handler;

    uint8_t buf_TX[HCOM_BUF_SIZE];
    uint8_t len_TX = 0;

    uint8_t buf_RX[HCOM_BUF_SIZE];
    uint8_t index_RX = 0;
    bool start_found = false;
    unsigned long last_rx_time = 0;

    uint8_t calc_checksum(uint8_t *buf, int len);
    bool check_checksum();
    bool receive();
    void retransmit();

public:
    HostComBase(Stream *serial, HcomHandler *handler, unsigned long interval = 20L);
    void setup();

    bool send_com(uint8_t com);
    bool send_data(uint8_t type, uint8_t *data, uint8_t len);
};

#endif
