//#define DEBUG
#include <DebugPrint.h>
#include "HostComSlave.h"

HostComSlave::HostComSlave(Stream *serial, HcomHandler *handler, unsigned long interval)
    : HostComBase(serial, handler, interval)
{
}

void HostComSlave::run()
{
    while (receive()) {
        if (!check_checksum()) {
            DEBUGP_LN("HCS->E:CHECKSUM");
            continue;
        }

        if (buf_RX[0] == HCOM_COM) {
            // In handler->handle_com(com) ruft der Slave direkt send_data(...) auf!
            handler->handle_com(buf_RX[1]);
        } else if (buf_RX[0] == HCOM_DATA) {
            uint8_t type = buf_RX[1];
            uint8_t len  = buf_RX[2] & 0x3F;
            uint8_t *data = &buf_RX[3];
            handler->handle_data(type, data, len);
        }
    }
}
