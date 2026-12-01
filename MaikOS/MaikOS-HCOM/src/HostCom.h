#ifndef HOSTCOM_H_
#define HOSTCOM_H_

#include <Arduino.h>
#include <Task.h>
#include "HcomHandler.h"

#define HCOM_BAUD_RATE SOFT_BAUD_RATE

enum HCOM_MSG{
    HCOM_NOP = 0,
    HCOM_FIN,
    HCOM_SYN,
    HCOM_SYN_ACK,
    HCOM_ACK,
    HCOM_DATA,
    HCOM_COM
};


enum HCOM_STATUS{
    HCOM_OFF = 0,
    HCOM_CONNECT,
    HCOM_START,
    HCOM_BUSY,
    HCOM_READY
};
    
class HostCom : public Task
{
private:
    uint8_t buf_TX[63+5];
    uint8_t buf_RX[63+5];

    uint8_t sequenz_TX;
    uint8_t sequenz_RX;
    uint8_t status_TX;
    uint8_t status_RX;
    uint8_t timeout_TX;
    uint8_t retries_TX;
    int len_TX;
    int index_RX;

    HcomHandler *handler;
    Stream *serial;
    
    uint8_t calc_checksum(uint8_t *buf, int len);
    bool check_checksum();
    void send();
    void send(uint8_t seq, uint8_t msg);
    void send(uint8_t com);
    void send(uint8_t type, uint8_t *data, uint8_t len);
    bool receive();
    void reset_TX();

    void run();
    
public:
    HostCom(Stream *serial,  HcomHandler *handler);
    
    void setup();
    bool send_com(uint8_t com);
    bool send_data(uint8_t type, uint8_t *data, uint8_t len);
};




#endif
