#define DEBUG

#include "CRC.h"
#include "DebugPrint.h"

#if (defined HAVE_EEPROM) || (defined BS_EEPROM_SIM)

CRC crc;

#if (defined BS_EEPROM_SIM)
unsigned long CRC::calc(uint8_t *data, int length)
{
    unsigned long crc = ~0L;

    for (uint8_t *index = data; index < data + length; ++index) {
        crc = table[(crc ^ *index) & 0x0f] ^ (crc >> 4);
        crc = table[(crc ^ (*index >> 4)) & 0x0f] ^ (crc >> 4);
        crc = ~crc;
    }

    DEBUGP("CRC: ");
    DEBUGP_VAR_LN(crc);
    return crc;
}
#endif

#if (defined HAVE_EEPROM)

#include <EEPROM.h>

unsigned long CRC::eeprom(int addr, int length)
{
    unsigned long crc = ~0L;

    for (int index = 0; index < length; ++index) {
        crc = table[(crc ^ EEPROM[addr + index]) & 0x0f] ^ (crc >> 4);
        crc = table[(crc ^ (EEPROM[addr + index] >> 4)) & 0x0f] ^ (crc >> 4);
        crc = ~crc;
    }

    DEBUGP("CRC EE: ");
    DEBUGP_VAR_LN(crc);
    return crc;
}
#endif

#endif //STM32
