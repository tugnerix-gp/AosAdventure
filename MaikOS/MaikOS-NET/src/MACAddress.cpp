#include "MACAddress.h"

void MACAddress::write(uint8_t *buf)
{
    for (int i = 0; i < MAC_SIZE; ++i){
        buf[i] = mac[i];
    }
}

void MACAddress::read(uint8_t *buf)
{
    for (int i = 0; i < MAC_SIZE; ++i){
        mac[i] = buf[i]; 
    }
}

String MACAddress::toString(char delimiter)
{
    String str(mac[0], 16);
    for (int i = 1; i < MAC_SIZE; ++i) {
        str += delimiter + String(mac[i], 16);
    }
    return str;
}

void MACAddress::fromString(String str, char delimiter)
{
    int start = 0, end = str.indexOf(delimiter);
    char buf[3];
    char *p;
    for (int i = 0; i < MAC_SIZE; ++i) {
        String sub = str.substring(start, end);
        sub.getBytes((unsigned char *) buf, sizeof(buf));
        buf[2] = 0;
        mac[i] = strtol(buf, &p, 16);
        end++;
        start = end;
        end = str.indexOf(delimiter, start);
    }
}
