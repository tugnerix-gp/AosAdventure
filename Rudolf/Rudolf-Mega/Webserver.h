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
#include <RudolfWebserver.h>
#include <SDWebserver.h>
#include "Rudolf.h"


#define HTTPD_PORT 80

#define METHOD_ANY   0
#define METHOD_GET   1
#define METHOD_POST  2


class Webserver :
    public MWebserver,
    public RudolfWebserver,
    public SDWebserver
{
  private:
    // Enter a MAC address and IP address for your controller below.
    // The IP address will be dependent on your local network:
    uint8_t method = METHOD_ANY;

    // Initialize the Ethernet server library
    // with the IP address and port you want to use
    // (port 80 is default for HTTP):
    EthernetServer server;
    bool httpd_started = false;

    void print_not_found_A(EthernetClient &client, String &url);
    void print_header_A(EthernetClient &client);
    void print_info_A(EthernetClient &client);
#ifdef USE_GRB
    void print_grb_A(EthernetClient &client);
#endif
#ifdef USE_PIXEL
    void print_pixel_A(EthernetClient &client);
#endif
#ifdef USE_MATRIX
    void print_matrix_A(EthernetClient &client);
#endif
    void print_panel_A(EthernetClient &client);
    void print_network_A(EthernetClient &client);
    void print_system_A(EthernetClient &client);
    void print_sd_info_A(EthernetClient &client);

    void handleClient();

  public:
    Webserver();
    void setup();
    void loop();
};

extern Webserver webserver;


#endif                          /* WEBSERVER_H_ */
