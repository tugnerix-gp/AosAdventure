//#define DEBUG
#include <DebugPrint.h>
#include "HostComBase.h"

HostComBase::HostComBase(Stream *serial, HcomHandler *handler, unsigned long interval)
    : Task(interval)
{
    this->serial = serial;
    this->handler = handler;
}

void HostComBase::setup()
{
    while (serial->available()) {
        serial->read();
    }
    index_RX = 0;
    start_found = false;
}

uint8_t HostComBase::calc_checksum(uint8_t *buf, int len)
{
    uint8_t checksum = 0;
    for (int i = 0; i < len; ++i) {
        checksum += buf[i];
    }
    return checksum;
}

void HostComBase::retransmit()
{
    if (len_TX > 0) {
        delay(3); // Kurze Umschaltpause für SoftwareSerial (Halb-Duplex)
        serial->write(buf_TX, len_TX);
    }
}

bool HostComBase::send_com(uint8_t com)
{
    int i = 0;
    buf_TX[i++] = HCOM_START_BYTE;
    buf_TX[i++] = HCOM_COM;
    buf_TX[i++] = com;
    buf_TX[i++] = calc_checksum(&buf_TX[1], 2);
    len_TX = i;
    
    delay(3);
    serial->write(buf_TX, len_TX);
    return true;
}

bool HostComBase::send_data(uint8_t type, uint8_t *data, uint8_t len)
{
    if (len > HCOM_MAX_PAYLOAD) {
        DEBUGP("HC->E:ILLEGAL_LEN=");
        DEBUGP_VAR_LN(len);
        return false;
    }

    int i = 0;
    buf_TX[i++] = HCOM_START_BYTE;
    buf_TX[i++] = HCOM_DATA;
    buf_TX[i++] = type;
    buf_TX[i++] = len;
    for (uint8_t j = 0; j < len; ++j) {
        buf_TX[i++] = data[j];
    }
    buf_TX[i++] = calc_checksum(&buf_TX[1], 3 + len);
    len_TX = i;

    delay(3);
    serial->write(buf_TX, len_TX);
    return true;
}

bool HostComBase::receive()
{
    int rx_cnt = serial->available();

    // 1. RX-Timeout: Unvollständige Pakete nach 100 ms verwerfen
    if ((start_found || index_RX > 0) && rx_cnt == 0 && (millis() - last_rx_time > 100)) {
        start_found = false;
        index_RX = 0;
        DEBUGP_LN("HC->E:RX_TIMEOUT");
    }

    if (rx_cnt > 0) {
        last_rx_time = millis();
    }

    // 2. Start-Byte 0xA5 suchen
    if (!start_found) {
        while (rx_cnt > 0) {
            uint8_t b = serial->read();
            rx_cnt--;
            if (b == HCOM_START_BYTE) {
                start_found = true;
                index_RX = 0;
                break;
            }
        }
        if (!start_found) {
            return false;
        }
    }

    // 3. Header lesen: buf_RX[0] = msg, buf_RX[1] = com/type, buf_RX[2] = csum/len
    while (rx_cnt > 0 && index_RX < 3) {
        buf_RX[index_RX++] = serial->read();
        rx_cnt--;
    }

    if (index_RX < 3) {
        return false;
    }

    // 4. Gesamtlänge (ohne Start-Byte) bestimmen
    int expected_len = 0;
    if (buf_RX[0] == HCOM_COM) {
        expected_len = 3; // [HCOM_COM] [com] [csum]
    } else if (buf_RX[0] == HCOM_DATA) {
        expected_len = 4 + (buf_RX[2] & 0x3F); // [HCOM_DATA] [type] [len] [data...] [csum]
    } else {
        // Unbekannter Pakettyp -> verwerfen
        start_found = false;
        index_RX = 0;
        return false;
    }

    if (expected_len > HCOM_BUF_SIZE) {
        start_found = false;
        index_RX = 0;
        DEBUGP_LN("HC->E:OVERFLOW");
        return false;
    }

    // 5. Restliche Bytes lesen
    while (rx_cnt > 0 && index_RX < expected_len) {
        buf_RX[index_RX++] = serial->read();
        rx_cnt--;
    }

    if (index_RX >= expected_len) {
        index_RX = 0;
        start_found = false;
        return true;
    }

    return false;
}

bool HostComBase::check_checksum()
{
    if (buf_RX[0] == HCOM_COM) {
        return (calc_checksum(buf_RX, 2) == buf_RX[2]);
    } else if (buf_RX[0] == HCOM_DATA) {
        uint8_t len = buf_RX[2] & 0x3F;
        return (calc_checksum(buf_RX, 3 + len) == buf_RX[3 + len]);
    }
    return false;
}
