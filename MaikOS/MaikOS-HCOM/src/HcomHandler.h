#ifndef HCOMHANDLER_H_
#define HCOMHANDLER_H_

#include <MaikOS.h>

#if defined LITTLE_ENDIAN_CPU

// HCOM Byte Order is LITTLE_ENDIAN (Intel)

#define htohs(x) x

#define htohl(x) x

#elif defined BIG_ENDIAN_CPU

#define htohs(x) ( (((x)&0xFF)<<8) | (((x)>>8)&0xFF) )

#define htohl(x) ( ((x)<<24 & 0xFF000000UL) | \
                   ((x)<< 8 & 0x00FF0000UL) | \
                   ((x)>> 8 & 0x0000FF00UL) | \
                   ((x)>>24 & 0x000000FFUL) )
#else
#error ("ENDIAN not defined!"):
#endif

class HcomHandler
{
public:
    virtual ~HcomHandler(){};
    virtual void start() = 0;
    virtual void handle_com(uint8_t com) = 0;
    virtual void handle_data(uint8_t type, uint8_t *data, uint8_t len) = 0;
};


#endif

