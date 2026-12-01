#ifndef SDWEBSERVER_H_
#define SDWEBSERVER_H_

#include <SDCardInfo.h>


class SDWebserver
{
public:
    void print_sdcard(Print &client, bool mounted);

    void print_sd_info(Print &client, SDCardInfo &sdcard);
};

#endif
