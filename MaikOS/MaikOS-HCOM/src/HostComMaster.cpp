//#define DEBUG
#include <DebugPrint.h>
#include "HostComMaster.h"

HostComMaster::HostComMaster(Stream *serial, HcomHandler *handler, unsigned long interval)
    : HostComBase(serial, handler, interval)
{
}

bool HostComMaster::request_com(uint8_t com)
{
    if (busy) return false;
    
    // Alten Müll im RX-Puffer vor neuer Anfrage leeren
    while (serial->available()) {
        serial->read();
    }
    index_RX = 0;
    start_found = false;

    busy = true;
    timeout_cnt = 0;
    retry_cnt = 0;
    return send_com(com);
}

bool HostComMaster::request_data(uint8_t type, uint8_t *data, uint8_t len)
{
    if (busy) return false;
    
    // Alten Müll im RX-Puffer vor neuer Anfrage leeren
    while (serial->available()) {
        serial->read();
    }
    index_RX = 0;
    start_found = false;

    busy = true;
    timeout_cnt = 0;
    retry_cnt = 0;
    return send_data(type, data, len);
}

void HostComMaster::run()
{
    // 1. Auf Antwort vom Slave prüfen
    while (receive()) {
        if (!check_checksum()) {
            DEBUGP_LN("HCM->E:CHECKSUM");
            continue;
        }

        busy = false;
        timeout_cnt = 0;
        retry_cnt = 0;

        if (buf_RX[0] == HCOM_DATA) {
            uint8_t type = buf_RX[1];
            uint8_t len  = buf_RX[2] & 0x3F;
            uint8_t *data = &buf_RX[3];
            handler->handle_data(type, data, len);
        } else if (buf_RX[0] == HCOM_COM) {
            handler->handle_com(buf_RX[1]);
        }
    }

    // 2. Timeout & Retry-Überwachung, falls Master auf Antwort wartet
    if (busy) {
        // Solange gerade Bytes eintreffen, Timeout nicht hochzählen
        if (start_found || serial->available() > 0) {
            return;
        }

        if (++timeout_cnt >= 20) { // 20 * 10 ms = 200 ms Timeout pro Versuch
            if (++retry_cnt >= 3) {
                DEBUGP_LN("HCM->E:MAX_RETRIES");
                busy = false;
                len_TX = 0;
            } else {
                DEBUGP_LN("HCM->RETRY");
                timeout_cnt = 0;
                retransmit();
            }
        }
    }
}
