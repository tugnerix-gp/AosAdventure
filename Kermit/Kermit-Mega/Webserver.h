/*
 * Webserver.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef WEBSERVER_H_
#define WEBSERVER_H_

#include "Network.h"
#include <Print.h>
#include <MWebserver.h>
#include <KermitWebserver.h>
#include <SDWebserver.h>


#define METHOD_ANY   0
#define METHOD_GET   1
#define METHOD_POST  2

#define TCP_HTTP_PORT 80

class Webserver :
    public MWebserver,
    public KermitWebserver,
    public SDWebserver
{
  private:
    uint8_t method = METHOD_ANY;

    // Initialize the Ethernet server library
    // with the IP address and port you want to use
    // (port 80 is default for HTTP):
    EthernetServer server;
    bool httpd_started = false;

    void print_not_found_A(EthernetClient &client, String &url);
    void print_header_A(EthernetClient &client);
    void print_info_A(EthernetClient &client);
    void print_graph_A(EthernetClient &client);
    void print_panel_A(EthernetClient &client);
    void print_app_A(EthernetClient &client);
    void print_network_A(EthernetClient &client);
    void print_system_A(EthernetClient &client);
    void print_sd_info_A(EthernetClient &client);

    void drawGraph(Print &client, bool sdcard_mounted);

    void handleClient();

  public:
 
    Webserver();
    void setup();
    void loop();
};

extern Webserver webserver;


#endif                          /* WEBSERVER_H_ */
