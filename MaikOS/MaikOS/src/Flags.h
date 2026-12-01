#ifndef FLAHS_H_
#define FLAGS_H_

#include "DebugPrint.h"

class Flags
{
public:

static inline bool get(uint8_t &flags, uint8_t n)
{
  ASSERT (n < sizeof(uint8_t) * 8, E_NUM_FLAGS);
  return (flags & (1 << n)) ? true : false;
}
    
static inline void set(uint8_t &flags, uint8_t n)
{
  ASSERT (n < sizeof(uint8_t) * 8, E_NUM_FLAGS);
  flags |= (1 << n);
}

static inline void clear(uint8_t &flags, uint8_t n)
{
  ASSERT (n < sizeof(uint8_t) * 8, E_NUM_FLAGS);
  flags &= (~(1 << n));
}


};

#endif //FLAGS_H_
