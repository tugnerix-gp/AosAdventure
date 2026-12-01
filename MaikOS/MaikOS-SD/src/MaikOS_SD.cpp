#include "MaikOS_SD.h"

MaikOS_SD maik_sd;

void MaikOS_SD::setup(MOS_SDCard *sdcard, MSyslog *syslog)
{
    this->sdcard = sdcard;
    this->syslog = syslog;
}


