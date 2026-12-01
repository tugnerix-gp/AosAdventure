#ifndef MOS_SDCARD_H_
#define MOS_SDCARD_H_

#include "SDCardInfo.h"

// SDFAT_FILE_TYPE is set in SdFatConfig.h to 1, 2 or 3
// 1 for FAT16/FAT32,
// 2 for exFAT,
// 3 for FAT16/FAT32 and exFAT.
// !3 is used as 1 is not working!

// set SD_FAT_TYPE to 0 for use SdFat/File as defined in SdFatConfig.h,
// we will not use this because:
// #warning File not defined because __has_include(FS.h)
//#define SD_FAT_TYPE 0 // not used !

// or set it to SDFAT_FILE_TYPE
#define SD_FAT_TYPE  SDFAT_FILE_TYPE

#if SD_FAT_TYPE == 0
//typedef SdFat sd_t;
//typedef File file_t;
#error SD_FAT_TYPE == 0 can not be used!
#elif SD_FAT_TYPE == 1
typedef SdFat32 sd_t;
typedef File32 file_t;
#error SD_FAT_TYPE == 1 can not be used!
#elif SD_FAT_TYPE == 2
typedef SdExFat sd_t;
typedef ExFile file_t;
#error SD_FAT_TYPE == 2 can not be used!
#elif SD_FAT_TYPE == 3
typedef SdFs sd_t;
typedef FsFile file_t;
#else  // SD_FAT_TYPE
#error Invalid SD_FAT_TYPE
#endif  // SD_FAT_TYPE

const uint8_t MAX_NAME_LEN = 32;
const uint8_t MAX_PATH_LEN = 128;


extern sd_t sd;
bool readline(file_t *file, char *buf, int max, int *len);


class MOS_SDCard : public SDCardInfo
{
protected:

public:
    SdSpiConfig *config;
    bool mounted = false;

    void setup(SdSpiConfig *config);

    void mount();
    void umount();

    void addCommands();
};


#endif
