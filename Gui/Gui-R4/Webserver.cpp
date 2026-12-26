/*
 * Webserver.cpp
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */


//#define DEBUG

#include <Flags.h>
#include <BasicNetSettings.h>
#include <ClientsNetSettings.h>
#include "Modules.h"
#include "SdCard.h"

Webserver::Webserver()
:
server(TCP_HTTP_PORT)
{
}


void Webserver::setup()
{
    if (Flags::get(basic_net.flags, SERVER_FLAG_WEB_ON)){
        server.begin();
        httpd_started = true;
        if (SYSLOGP_INFO){
            SYSLOGP("HTTP server ON");
            SYSLOGP_END;
        }
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("HTTP server OFF");
            SYSLOGP_END;
        }
    }
}

void Webserver::loop()
{
    if (network.link){
        if (httpd_started){
            handleClient();
        }
    }
}

void Webserver::handleClient()
{
    // listen for incoming clients
    WiFiClient client = server.available();
    if (client) {
        DEBUGP_LN("new client");
        client.setTimeout(400); // Verkürzt readStringUntil() von 1000 ms auf 400 ms!
        unsigned long clientStartMs = millis();
        String currentLine = "";
        String url = "";
        String ressource = "";
        String param = "";
        String value = "";
        bool SystemReset = false;
        bool PrintSDCardInfo = false;
        bool PrintWifiInfo = false;

        method = METHOD_ANY;
        while (client.connected()) {
            if (millis() - clientStartMs > 3000) { // Hartes Limit: max. 3 Sekunden!
                DEBUGP_LN("HTTP client timeout!");
                break;
            }
            if (client.available()) {
                currentLine = client.readStringUntil('\n');
                DEBUGP_VAR(currentLine);
                if (currentLine.startsWith("GET")) {
                    method = METHOD_GET;
                    url = currentLine.substring(currentLine.indexOf('/'), currentLine.lastIndexOf(' '));
                    ressource = url.substring(url.indexOf('/'), url.indexOf('?'));
                    param = url.substring(url.indexOf('?'), url.indexOf('='));
                    param.remove(0, 1);
                    value = url.substring(url.indexOf('='), url.indexOf(' '));
                    value.remove(0, 1);
                } else if (currentLine.startsWith("POST")) {
                    method = METHOD_POST;
                    ressource = currentLine.substring(currentLine.indexOf('/'), currentLine.lastIndexOf(' '));
                }
                if (method == METHOD_GET) {
                    // an http request ends with a blank line (<CR><LF>)
                    if (currentLine.length() <= 2) {
                        DEBUGP_LN("GET request end:");
                        DEBUGP("\t URL: ");
                        DEBUGP_VAR_LN(url);
                        DEBUGP("\t ressource: ");
                        DEBUGP_VAR_LN(ressource);
                        DEBUGP("\t parameter: ");
                        DEBUGP_VAR_LN(param);
                        DEBUGP("\t value: ");
                        DEBUGP_VAR_LN(value);
                        if (ressource.compareTo(F("/info.html")) == 0) {
                            print_header_A(client);
                            print_info(client);
                            print_footer(client);
                            break;
                        } else if (ressource.compareTo(F("/network.html")) == 0) {
                            print_network_A(client);
                            break;
                        } else if (ressource.compareTo(F("/system.html")) == 0) {
                            print_system_A(client);
                            break;
                        } else if (ressource.compareTo(F("/")) == 0) {
                            // default page
                            DEBUGP_LN("default page");
                            print_header_A(client);
                            print_info(client);
                            print_footer(client);
                            break;
                        } else {
                            // handle not found
                            DEBUGP_LN("404 error, page not found");
                            print_not_found_A(client, url);
                            break;
                        }
                    }
                } else if (method == METHOD_POST) {
                    // an http request ends with a blank line (<CR><LF>)
                    if (currentLine.length() <= 2) {
                        DEBUGP_LN("POST request end:");
                        DEBUGP("\t ressource: ");
                        DEBUGP_VAR_LN(ressource);

                        currentLine = client.readStringUntil('\n');
                        DEBUGP_VAR_LN(currentLine);
                        param = currentLine.substring(0, currentLine.indexOf('='));
                        value = currentLine.substring(currentLine.indexOf('='), currentLine.length());
                        value.remove(0, 1);
                        DEBUGP("\t parameter: ");
                        DEBUGP_VAR_LN(param);
                        DEBUGP("\t value: ");
                        DEBUGP_VAR_LN(value);

                        if (ressource.compareTo(F("/network.html")) == 0) {
                            if (handle_network(param, value));
                            else if (handle_clients(param, value, clients_net));
                            else if (handle_wifi(param, value));
                            else if (param.compareTo(F("wifi")) == 0) {
                                if (value.compareTo(F("scan")) == 0) {
                                    PrintWifiInfo = true;
                                }
                            } else DEBUGP_LN("inval param!");
                            if (PrintWifiInfo){
                                print_wifi_scan_A(client);
                            } else {
                                print_network_A(client);
                            }
                            break;
                        } else if (ressource.compareTo(F("/system.html")) == 0) {
                            if (param.compareTo(F("syslog-level")) == 0) {
                                settings.app.syslog_level = value.toInt();
                            } else if (param.compareTo(F("save")) == 0) {
                                if (value.compareTo(F("all")) == 0) {
                                    settings.write();
                                }
                            } else if (param.compareTo(F("default")) == 0) {
                                if (value.compareTo(F("all")) == 0) {
                                    settings.set_default();
                                }
                            } else if (param.compareTo(F("system")) == 0) {
                                if (value.compareTo(F("reset")) == 0) {
                                    SystemReset = true;
                                }
                            } else if (param.compareTo(F("eeprom")) == 0) {
                                if (value.compareTo(F("clear")) == 0) {
                                    settings.eeprom_clear();
                                }
                            } else if (param.compareTo(F("sd")) == 0) {
                                if (value.compareTo(F("info")) == 0) {
                                    PrintSDCardInfo = true;
                                } else if (value.compareTo(F("mount")) == 0) {
                                    sdcard.mount();
                                } else if (value.compareTo(F("umount")) == 0) {
                                    sdcard.umount();
                                }
                            } else DEBUGP_LN("inval param!");
                            if (PrintSDCardInfo){
                                print_sd_info_A(client);
                            } else {
                                print_system_A(client);
                            }
                            break;
                        } else {
                            // handle not found
                            DEBUGP_LN("404 error, page not found");
                            print_not_found_A(client, url);
                            break;
                        }
                    }
                } else {
                    DEBUGP_LN("Method not supported");
                }
            }
        }
        // give the web browser time to receive the data
        delay(1);
        // close the connection:
        client.stop();
        DEBUGP_LN("client disconnected");
        if (SystemReset)
            error.reset();
    }
}



void Webserver::print_not_found_A(WiFiClient &client, String &url)
{
    print_http_404(client);
    client.PRINT("File Not Found\n\n");
    client.PRINT("URI: ");
    client.PRINT_VAR(url);
    client.PRINT("\n");
}

void Webserver::print_header_A(WiFiClient &client)
{
    print_http_ok(client);
    print_header(client, network.hostname.c_str());
    client.PRINT(
        "<a href='/info.html'><b>Info</b></a>\n"
        );
    print_menu(client);
}


void Webserver::print_info(WiFiClient &client)
{
    client.PRINT_LN("<b>Info</b>\n");
}


void Webserver::print_network_A(WiFiClient &client)
{
    print_header_A(client);
    print_network(client);
    print_clients(client, clients_net);
    print_wifi(client);
    print_footer(client);
}


void Webserver::print_system_A(WiFiClient &client)
{
    char buf[32];
    print_header_A(client);
    print_system(client, VERSION_STR, BOARD_NAME);
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_WEB, &now);
    print_date(client, buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_WEB, &now);
    print_time(client, buf);
    print_mem_info(client, panel.freeRam(), 0);
    print_syslog_level(client, settings.app.syslog_level);
    print_save_settings(client);
    print_reset(client);
    print_eeprom(client);
    print_sdcard(client, sdcard.mounted);
    print_system_end(client);
    print_footer(client);
}


void Webserver::print_sd_info_A(WiFiClient &client)
{
    print_header_A(client);
    print_sd_info(client, sdcard);
}

void Webserver::print_wifi_scan_A(WiFiClient &client)
{
    print_header_A(client);
    print_wifi_scan(client);
}
