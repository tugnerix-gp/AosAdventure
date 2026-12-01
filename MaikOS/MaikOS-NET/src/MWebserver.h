#ifndef MWEBSERVER_H_
#define MWEBSERVER_H_

#include <DebugPrint.h>
#include "ClientsNetSettings.h"


class MWebserver
{
public:
    // do not call, ist used by header
    void print_style(Print &client);
    // do not call, is used by header
    void print_script(Print &client);

    // some server need to print the http header  
    void print_http_ok(Print &client);
    void print_http_404(Print &client);
    
    // html
    void print_header(Print &client, const char *host_name);
    // ... print your menu entries between header and menu 
    void print_menu(Print &client);
    // ... print page 
    void print_footer(Print &client);

    // network page
    void print_network(Print &client);
    // opt
    void print_clients(Print &client, ClientsNetSettings &clients_net);
    // system page
    void print_system(Print &client, const char *version, const char *board);
    // opt
    void print_date(Print &client, const char *date);
    // opt
    void print_time(Print &client, const char *time);
    // opt
    void print_mem_info(Print &client, uint32_t free_stack, uint32_t free_heap);
    // opt
    void print_syslog_level(Print &client, int8_t level);
    // opt
    void print_save_settings(Print &client);
    // opt
    void print_reset(Print &client);
    // opt
    void print_eeprom(Print &client);
    // must be used!
    void print_system_end(Print &client);

    // handle network page params
    bool handle_network(String &param, String &value);
    // handle network page clients params
    bool handle_clients(String &param, String &value, ClientsNetSettings &clients_net);
};

#endif
