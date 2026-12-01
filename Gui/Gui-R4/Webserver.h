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
#include <WifiWebserver.h>
#include <SDWebserver.h>

#define METHOD_ANY   0
#define METHOD_GET   1
#define METHOD_POST  2

#define TCP_HTTP_PORT 80


class Webserver :
    public MWebserver,
    public WifiWebserver,
    public SDWebserver
{
  private:
    uint8_t method = METHOD_ANY;

    WiFiServer server;
    bool httpd_started = false;

    void print_not_found_A(WiFiClient &client, String &url);
    void print_header_A(WiFiClient &client);
    void print_info(WiFiClient &client);
    void print_network_A(WiFiClient &client);
    void print_system_A(WiFiClient &client);
    void print_sd_info_A(WiFiClient &client);
    void print_wifi_scan_A(WiFiClient &client);

    void handleClient();

  public:
    
    Webserver();
    void setup();
    void loop();
};

#endif                          /* WEBSERVER_H_ */
