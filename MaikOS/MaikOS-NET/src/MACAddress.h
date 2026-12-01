#ifndef MACADDRESS_H_
#define MACADDRESS_H_

#include <Arduino.h>


#define MAC_SIZE 6

class MACAddress
{
private:

public:
    byte mac[MAC_SIZE];

    void write(uint8_t *buf);
    void read(uint8_t *buf);

    String toString(char delimiter);
    void fromString(String str, char delimiter);

};

#endif
