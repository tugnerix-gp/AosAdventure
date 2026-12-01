#include <DebugPrint.h>
#include "SDCardInfo.h"
#include "MOS_SDCard.h"

void SDCardInfo::cidDmp(Print &ps)
{
    ps.PRINT("Manufacturer ID: ");
    ps.PRINT_VAR_LN(cid.mid);
    ps.PRINT("OEM ID: ");
    ps.PRINT_FMT(cid.oid[0], HEX);
    ps.PRINT(",");
    ps.PRINT_FMT_LN(cid.oid[1], HEX);
    ps.PRINT("Product: ");
    for (uint8_t i = 0; i < 5; i++) {
        ps.PRINT_VAR(cid.pnm[i]);
    }
#if defined SDFAT_ORIGINAL
    ps.PRINT("\nRevision: ");
    ps.PRINT_VAR(cid.prvN());
    ps.PRINT(".");
    ps.PRINT_VAR_LN(cid.prvM());;
    ps.PRINT("Serial number: ");
    ps.PRINT_VAR_LN(cid.psn());
    ps.PRINT("Manufacturing date: ");
    ps.PRINT_VAR(cid.mdtMonth());
    ps.PRINT("/");
    ps.PRINT_VAR_LN(cid.mdtYear());
#elif defined SDFAT_ESP8266
    ps.PRINT("\nRevision: ");
    ps.PRINT_VAR(cid.prv_n);
    ps.PRINT(".");
    ps.PRINT_VAR_LN(cid.prv_m);;
    ps.PRINT("Serial number: ");
    ps.PRINT_VAR_LN(cid.psn);
    ps.PRINT("Manufacturing date: ");
    ps.PRINT_VAR(cid.mdt_month);
    ps.PRINT("/");
    ps.PRINT_VAR_LN(2000 + 16*cid.mdt_year_high + cid.mdt_year_low);
#endif
}


#if defined SDFAT_ORIGINAL
void SDCardInfo::csdDmp(Print &ps)
{
    eraseSize = csd.eraseSize();

    ps.PRINT("Card size: ");
    ps.PRINT_VAR(0.000512 * csd.capacity());
    ps.PRINT_LN(" MB");

    ps.PRINT("Flash erase size: ");
    ps.PRINT_VAR(eraseSize);
    ps.PRINT_LN(" blocks");

    ps.PRINT("Erase single block: ");
    if (csd.eraseSingleBlock()) {
        ps.PRINT_LN("true");
    } else {
        ps.PRINT_LN("false");
    }

    ps.PRINT("Data after erase: ");
    if (scr.dataAfterErase()) {
        ps.PRINT_LN("ones");
    } else {
        ps.PRINT_LN("zeros\n");
    }
}
#elif defined SDFAT_ESP8266
void SDCardInfo::csdDmp(Print &ps) {
  bool eraseSingleBlock;
  if (csd.v1.csd_ver == 0) {
    eraseSingleBlock = csd.v1.erase_blk_en;
    eraseSize = (csd.v1.sector_size_high << 1) | csd.v1.sector_size_low;
  } else if (csd.v2.csd_ver == 1) {
    eraseSingleBlock = csd.v2.erase_blk_en;
    eraseSize = (csd.v2.sector_size_high << 1) | csd.v2.sector_size_low;
  } else {
    ps.PRINT_LN("E: csd version error");
    return;
  }
  eraseSize++;
  ps.PRINT("Card size: ");
  ps.PRINT_VAR(0.000512 * sdCardCapacity(&csd));
  ps.PRINT_LN(" MB");

  ps.PRINT("Flash erase size: ");
  ps.PRINT_VAR(eraseSize);
  ps.PRINT_LN(" blocks");

  ps.PRINT("Erase single block: ");
  if (eraseSingleBlock) {
    ps.PRINT_LN("true");
  } else {
    ps.PRINT_LN("false");
  }
}
#endif


void SDCardInfo::errorPrint(Print &ps)
{
    if (sd.sdErrorCode()) {
        ps.PRINT("SD error code: ");
        printSdErrorSymbol(&ps, sd.sdErrorCode());
        ps.PRINT(" = ");
        ps.PRINT_FMT_LN(sd.sdErrorCode(), HEX);
        ps.PRINT("SD error data = ");
        ps.PRINT_FMT_LN(sd.sdErrorData(), HEX);
    }
}


void SDCardInfo::printCardType(Print &ps)
{
    ps.PRINT("Card type: ");

    switch (sd.card()->type()) {
    case SD_CARD_TYPE_SD1:
        ps.PRINT_LN("SD1");
        break;

    case SD_CARD_TYPE_SD2:
        ps.PRINT_LN("SD2");
        break;

    case SD_CARD_TYPE_SDHC:
#if defined SDFAT_ORIGINAL
        if (csd.capacity() < 70000000) {
            ps.PRINT_LN("SDHC");
        } else {
            ps.PRINT_LN("SDXC");
        }
#elif defined SDFAT_ESP8266
        if (sdCardCapacity(&csd) < 70000000) {
            ps.PRINT_LN("SDHC");
        } else {
            ps.PRINT_LN("SDXC");
        }
#endif
        break;

    default:
        ps.PRINT_LN("Unknown");
    }
}


#if defined SDFAT_ORIGINAL
void SDCardInfo::print_info(Print &ps)
{
    if (!sd.card()->readCID(&cid) || !sd.card()->readCSD(&csd) ||
        !sd.card()->readOCR(&ocr) || !sd.card()->readSCR(&scr)) {
        ps.PRINT_LN("E: SD read info failed!");
        errorPrint(ps);
        return;
    }
    printCardType(ps);
    ps.PRINT("SD spec ver: ");
    ps.PRINT_VAR_LN(0.01 * scr.sdSpecVer());
    ps.PRINT("High speed mode: ");
    if (scr.sdSpecVer() && sd.card()->cardCMD6(0X00FFFFFF, cmd6Data) && (2 & cmd6Data[13])) {
        ps.PRINT_LN("true");
    } else {
        ps.PRINT_LN("false");
    }
    cidDmp(ps);
    csdDmp(ps);
    ps.PRINT("OCR: ");
    ps.PRINT_FMT_LN(ocr, HEX);
    
    ps.PRINT("Type is FAT");
    ps.PRINT_VAR_LN(sd.fatType());
    ps.PRINT("Card size: ");
    ps.PRINT_VAR(sd.card()->sectorCount() * 512);
    ps.PRINT_LN(" bytes");
}
#elif defined SDFAT_ESP8266
void SDCardInfo::print_info(Print &ps)
{
    if (!sd.card()->readCID(&cid) ||
        !sd.card()->readCSD(&csd) ||
        !sd.card()->readOCR(&ocr)) {
        ps.PRINT_LN("E: SD read info failed");
        errorPrint(ps);
        return;
    }
    printCardType(ps);
    cidDmp(ps);
    csdDmp(ps);
    ps.PRINT("OCR: ");
    ps.PRINT_FMT_LN(ocr, HEX);

    ps.PRINT("Type is FAT");
    ps.PRINT_VAR_LN(sd.fatType());
    ps.PRINT("Card size: ");
    ps.PRINT_VAR(sd.card()->sectorCount() * 512);
    ps.PRINT_LN(" bytes");
}
#endif
