#ifndef MAIK_OS_SD_H_
#define MAIK_OS_SD_H_

#include <DebugPrint.h>
#include "MSyslog.h"
#include "MOS_SDCard.h"

class MaikOS_SD
{
private:

public:
    MSyslog *syslog = NULL;
    MOS_SDCard *sdcard = NULL;
    
    void setup(MOS_SDCard *sdcard, MSyslog *syslog);
};

extern MaikOS_SD maik_sd;

#endif
