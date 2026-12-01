
#include <DebugPrint.h>
#include "SDWebserver.h"


void SDWebserver::print_sdcard(Print &client, bool mounted)
{
// Script
    client.PRINT(
        "<script>\n"
        "function mount() {\n"
        "post('system.html', 'sd', 'mount');\n"
        "}\n"
        "function umount() {\n"
        "post('system.html', 'sd', 'umount');\n"
        "}\n"
        "function sd_info() {\n"
        "post('system.html', 'sd', 'info');\n"
        "}\n"
        "</script>\n"
        );
// SD Info
    client.PRINT(
        "<tr><td>SD Card</td><td>\n"
        );
    if (mounted == true) {
        client.PRINT(
            "<input type='checkbox' onclick='umount()'checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' onclick='mount()'>\n"
            );
    }
    client.PRINT(
        "<button type='button' onclick='sd_info()'>Print Info</button>\n"
        "</td></tr>\n"
        );
}


void SDWebserver::print_sd_info(Print &client, SDCardInfo &sdcard)
{
    client.PRINT(
        "<b>SD Info:</b>\n"
        "<plaintext>"
        );
    sdcard.print_info(client);
}
