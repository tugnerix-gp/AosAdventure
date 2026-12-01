#ifndef IP_ADDRESS_H_
#define IP_ADDRESS_H_

#include <Arduino.h>
#include <IPAddress.h>

class IP_Address
{
private:
public:

static inline String toString(const IPAddress &a)
{
  return String(a[0]) + "." + a[1] + "." + a[2] + "." + a[3];
}
  
static inline void write(uint8_t *buf, const IPAddress &a)
{
    buf[0] = a[0];
    buf[1] = a[1];
    buf[2] = a[2];
    buf[3] = a[3];
}
    
static inline void read(const uint8_t * const buf, IPAddress &a)
{
    a[0] = buf[0];
    a[1] = buf[1];
    a[2] = buf[2];
    a[3] = buf[3];
}
    

};

#endif
