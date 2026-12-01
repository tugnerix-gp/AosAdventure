#ifndef SDCARDINFO_H_
#define SDCARDINFO_H_

#include <Arduino.h>
#include <MOS_Boards.h>

#if (defined MOS_ESP)
#include <ESP8266SdFat.h>
#define SDFAT_ESP8266
#elif (defined MOS_RP2040)
#include <RP2040SdFat.h>
#define SDFAT_ORIGINAL
#else
#include "SdFat.h"
#define SDFAT_ORIGINAL
#endif

class SDCardInfo
{
private:
    cid_t cid;
    csd_t csd;
    uint32_t ocr;
    uint32_t eraseSize;

#if defined SDFAT_ORIGINAL
    scr_t scr;
    uint8_t cmd6Data[64];
#endif    


    void cidDmp(Print &ps);
    void csdDmp(Print &ps);
    void printCardType(Print &ps);

protected:
    void errorPrint(Print &ps);

public:

    void print_info(Print &ps);

};

#endif
