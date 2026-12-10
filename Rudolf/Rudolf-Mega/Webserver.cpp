/*
 * Webserver.cpp
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <SPI.h>
#include <Flags.h>
#include <BasicNetSettings.h>
#include <ClientsNetSettings.h>
#include <GRB_Strip.h>
#include "Moduls.h"

Webserver webserver;

Webserver::Webserver()
:
server(HTTPD_PORT)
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
    // server.aveilable returns a client object. This is not a reference?
    // so we pass it as reference to the print functions.
    EthernetClient client = server.available();
    if (client) {
        DEBUGP_LN("new client");
        client.setTimeout(200); // Verkürzt readStringUntil() von 1000 ms auf 200 ms!
        unsigned long clientStartMs = millis();
        String currentLine = "";
        String url = "";
        String ressource = "";
        String param = "";
        String value = "";
        bool SystemReset = false;
        bool PrintSDCardInfo = false;
        method = METHOD_ANY;
        while (client.connected()) {
            if (millis() - clientStartMs > 1500) { // Hartes Limit: max. 1,5 Sekunden!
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
                    url = currentLine.substring(currentLine.indexOf('/'), currentLine.lastIndexOf(' '));
                    ressource = url.substring(url.indexOf('/'), url.indexOf('?'));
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
                            print_info_A(client);
                            break;
                        } else if (ressource.compareTo(F("/panel.html")) == 0) {
                            print_panel_A(client);
                            break;
#ifdef USE_GRB
                        } else if (ressource.compareTo(F("/grb.html")) == 0) {
                            print_grb_A(client);
                            break;
#endif
#ifdef USE_PIXEL
                        } else if (ressource.compareTo(F("/pixel.html")) == 0) {
                            print_pixel_A(client);
                            break;
#endif
#ifdef USE_MATRIX                            
                        } else if (ressource.compareTo(F("/matrix.html")) == 0) {
                            print_matrix_A(client);
                            break;
#endif
                        } else if (ressource.compareTo(F("/network.html")) == 0) {
                            print_network_A(client);
                            break;
                        } else if (ressource.compareTo(F("/system.html")) == 0) {
                            print_system_A(client);
                            break;
                        } else if (ressource.compareTo(F("/")) == 0) {
                            // default page
                            DEBUGP_LN("default page");
                            print_info_A(client);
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
                        if (ressource.compareTo(F("/info.html")) == 0) {
                            if (param.compareTo(F("mode")) == 0) {
                                rudolf.app.mode = value.toInt();
                            } else if (param.compareTo(F("modename")) == 0) {
                                mode.set_name(value);
                            } else if (param.compareTo(F("mode_cycle")) == 0) {
                                if (value.compareTo(F("on")) == 0) {
                                    Flags::set(rudolf.app.flags, APP_FLAG_MODE_CYCLE);
                                } else if (value.compareTo(F("off")) == 0) {
                                    Flags::clear(rudolf.app.flags, APP_FLAG_MODE_CYCLE);
                                }
                            } else if (param.compareTo(F("mode_save")) == 0) {
                                if (value.compareTo(F("all")) == 0) {
                                    mode.write();
                                }
                            } else if (param.compareTo(F("mode_load")) == 0) {
                                if (value.compareTo(F("all")) == 0) {
                                    mode.read();
                                }
                            } else if (param.compareTo(F("mode_default")) == 0) {
                                if (value.compareTo(F("all")) == 0) {
                                    mode.set_default();
                                }
                            } else DEBUGP_LN("inval param!");
                            print_info_A(client);
                            break;
                        } else if (ressource.compareTo(F("/panel.html")) == 0) {
                            if (param.compareTo(F("brightness")) == 0) {
                                rudolf.app.brightness = value.toInt();
#ifdef USE_PIXEL
                                pixel_strip1.setBrightness();
#endif
#ifdef USE_MATRIX
                                matrix.setBrightness();
#endif
                            } else if (param.compareTo(F("relay0")) == 0) {
                                if (value.compareTo(F("on")) == 0) {
                                    DEBUGP_LN("Relay 0 = ON");
                                    relay.set(RELAY_0);
                                } else if (value.compareTo(F("off")) == 0) {
                                    DEBUGP_LN("Relay 0 = OFF");
                                    relay.clear(RELAY_0);
                                }
                            } else if (param.compareTo(F("relay1")) == 0) {
                                if (value.compareTo(F("on")) == 0) {
                                    DEBUGP_LN("Relay 1 = ON");
                                    relay.set(RELAY_1);
                                } else if (value.compareTo(F("off")) == 0) {
                                    DEBUGP_LN("Relay 1 = OFF");
                                    relay.clear(RELAY_1);
                                }
                            } else DEBUGP_LN("inval param!");
                            print_panel_A(client);
                            break;
#ifdef USE_GRB
                        } else if (ressource.compareTo(F("/grb.html")) == 0) {
                            if (handle_grb(param, value, grb_strip1));
                            else DEBUGP_LN("inval param!");
                            print_grb_A(client);
                            break;
#endif
#ifdef USE_PIXEL
                        } else if (ressource.compareTo(F("/pixel.html")) == 0) {
                            if (handle_pixel(param, value, pixel_strip1));
                            else if (handle_meter(param, value, meter));
                            else DEBUGP_LN("inval param!");
                            print_pixel_A(client);
                            break;
#endif
#ifdef USE_MATRIX
                        } else if (ressource.compareTo(F("/matrix.html")) == 0) {
                            if (handle_matrix(param, value, matrix));
                            else DEBUGP_LN("inval param!");
                            print_matrix_A(client);
                            break;
#endif
                        } else if (ressource.compareTo(F("/network.html")) == 0) {
                            if (handle_network(param, value));
                            else if (handle_clients(param, value, clients_net));
                            else DEBUGP_LN("inval param!");
                            print_network_A(client);
                            break;
                        } else if (ressource.compareTo(F("/system.html")) == 0) {
                            if (param.compareTo(F("syslog-level")) == 0) {
                                rudolf.app.syslog_level = value.toInt();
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
                        } else if (ressource.compareTo(F("/")) == 0) {
                            // default page
                            DEBUGP_LN("print default page");
                            print_info_A(client);
                            break;
                        } else {
                            // handle not found
                            DEBUGP_LN("404 error, page not found");
                            print_not_found_A(client, url);
                            break;
                        }
                    }
                } else {
                     // not supported method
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


void Webserver::print_not_found_A(EthernetClient &client, String &url)
{
    print_http_404(client);
    client.PRINT("File Not Found\n\n");
    client.PRINT("URI: ");
    client.PRINT_VAR(url);
    client.PRINT("\n");
}


void Webserver::print_header_A(EthernetClient &client)
{
    print_http_ok(client);
    print_header(client, network.hostname.c_str());
    client.PRINT(
        "<a href='/info.html'><b>Info</b></a>\n"
#ifdef USE_GRB
        "<a href='/grb.html'><b>GRB</b></a>\n"
#endif
#ifdef USE_PIXEL
        "<a href='/pixel.html'><b>Pixel</b></a>\n"
#endif
#ifdef USE_MATRIX
        "<a href='/matrix.html'><b>Matrix</b></a>\n"
#endif
        "<a href='/panel.html'><b>Panel</b></a>\n"
        );
    print_menu(client);
}

void Webserver::print_info_A(EthernetClient &client)
{
    print_header_A(client);
    print_info(client, mode.get_name().c_str());
    print_footer(client);
}

void Webserver::print_panel_A(EthernetClient &client)
{
    print_header_A(client);
    print_panel(client);
    print_relay0(client, relay.get(RELAY_0));
    print_relay1(client, relay.get(RELAY_1));
    client.PRINT(
        "<tr><td>Poti</td><td>"
        );
    client.PRINT_VAR(String(panel.poti_val));
    client.PRINT(
        "</td></tr>\n"
        "<tr><td>Button</td><td>"
        );
    if (panel.button_state_pressed) {
        client.PRINT(
            "pressed"
            );
    } else {
        client.PRINT(
            "released"
            );
    }
    client.PRINT(
        "</td></tr>\n"
        );
    print_panel_end(client);
    print_footer(client);
}


#ifdef USE_GRB
void Webserver::print_grb_A(EthernetClient &client)
{
    print_header_A(client);
    print_grb(client, grb_strip1);
    print_footer(client);
}
#endif



#ifdef USE_PIXEL
void Webserver::print_pixel_A(EthernetClient &client)
{
    print_header_A(client);
    print_pixel(client, pixel_strip1);
    print_meter(client, meter);
    print_footer(client);
}
#endif



#ifdef USE_MATRIX
void Webserver::print_matrix_A(EthernetClient &client)
{
    print_header_A(client);
    print_matrix(client, matrix);
    print_footer(client);
}
#endif

void Webserver::print_network_A(EthernetClient &client)
{
    print_header_A(client);
    print_network(client);
    print_clients(client, clients_net);
    print_footer(client);
}



void Webserver::print_system_A(EthernetClient &client)
{
    char buf[32];
    print_header_A(client);
    print_system(client, VERSION_STR, BOARD_NAME);
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_WEB, &now);
    print_date(client, buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_WEB, &now);
    print_time(client, buf);
    print_mem_info(client, panel.freeStack(), panel.freeHeap());
    print_syslog_level(client, rudolf.app.syslog_level);
    print_save_settings(client);
    print_reset(client);
    print_eeprom(client);
    print_sdcard(client, sdcard.mounted);
    print_system_end(client);
    print_footer(client);
}


void Webserver::print_sd_info_A(EthernetClient &client)
{
    print_header_A(client);
    print_sd_info(client, sdcard);
}
