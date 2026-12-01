
//#define DEBUG

#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266mDNS.h>
#include <ESP8266WebServer.h>
#include <StreamString.h>
#include <Flags.h>
#include "Modules.h"


AWebserver webserv;

ESP8266WebServer server(80);


static void print_header(StreamString &client)
{
    webserv.print_header(client, network.hostname.c_str());
    client.PRINT(
        "<a href='/info.html'><b>Info</b></a>\n"
#ifdef USE_PIXEL
        "<a href='/pixel.html'><b>Pixel</b></a>\n"
#endif
#ifdef USE_MATRIX
        "<a href='/matrix.html'><b>Matrix</b></a>\n"
#endif
        "<a href='/panel.html'><b>Panel</b></a>\n"
        );
    webserv.print_menu(client);
}


static void handleInfo()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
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
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    webserv.print_info(client, mode.get_name().c_str());
    webserv.print_footer(client);
    server.send(200, "text/html", client.c_str());
}


static void handlePanel()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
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
            } else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    webserv.print_panel(client);
    webserv.print_relay0(client, relay.get(RELAY_0));
    webserv.print_panel_end(client);
    webserv.print_footer(client);
    server.send(200, "text/html", client.c_str());
}

#ifdef USE_PIXEL
static void handlePixel()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);

            if (webserv.handle_pixel(param, value, pixel_strip1));
            else if (webserv.handle_meter(param, value, meter));
            else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    webserv.print_pixel(client, pixel_strip1);
    webserv.print_meter(client, meter);
    webserv.print_footer(client);
    server.send(200, "text/html", client.c_str());
}
#endif

#ifdef USE_MATRIX
static void handleMatrix()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            
            if (webserv.handle_matrix(param, value, matrix));
            else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    webserv.print_matrix(client, matrix);
    webserv.print_footer(client);
    server.send(200, "text/html", client.c_str());
}
#endif

static void handleNetwork()
{
    bool PrintWifiInfo = false;
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            
            if (webserv.handle_network(param, value));
            else if (webserv.handle_clients(param, value, clients_net));
            else if (webserv.handle_wifi(param, value));
            else if (param.compareTo(F("wifi")) == 0) {
                if (value.compareTo(F("scan")) == 0) {
                    PrintWifiInfo = true;
                }
            } else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    if (PrintWifiInfo){
        webserv.print_wifi_scan(client);
    } else {
        webserv.print_network(client);
        webserv.print_clients(client, clients_net);
        webserv.print_wifi(client);
        webserv.print_footer(client);
    }
    server.send(200, "text/html", client.c_str());
}

static void handleSystem()
{
    bool SystemReset = false;
    bool PrintSDCardInfo = false;
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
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
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    if (PrintSDCardInfo){
        webserv.print_sd_info(client, sdcard);
    } else {
        time_t now;
        tm tm;
        char buf[32];
        time(&now);
        localtime_r(&now, &tm);
        webserv.print_system(client, VERSION_STR, BOARD_NAME);
        strftime(buf, sizeof(buf), DATE_PATTERN_WEB, &tm);
        webserv.print_date(client, buf);
        strftime(buf, sizeof(buf), TIME_PATTERN_WEB, &tm);
        webserv.print_time(client, buf);
        webserv.print_mem_info(client, panel.stackSize(), panel.freeHeapSize());
        webserv.print_syslog_level(client, rudolf.app.syslog_level);
        webserv.print_save_settings(client);
        webserv.print_reset(client);
        webserv.print_eeprom(client);
        webserv.print_sdcard(client, sdcard.mounted);
        webserv.print_system_end(client);
        webserv.print_footer(client);
    }
    server.send(200, "text/html", client.c_str());
    if (SystemReset){
        error.reset();
    }
}

static void handleNotFound()
{
  String message = "File Not Found\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";

  for (uint8_t i = 0; i < server.args(); i++) {
      message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }

  server.send(404, "text/plain", message);
}



void AWebserver::setup()
{
    if (Flags::get(basic_net.flags, SERVER_FLAG_WEB_ON))
    {
        server.on(F("/"), handleInfo);
        server.on(F("/info.html"), handleInfo);
#ifdef USE_PIXEL
        server.on(F("/pixel.html"), handlePixel);
#endif
#ifdef USE_MATRIX
        server.on(F("/matrix.html"), handleMatrix);
#endif
        server.on(F("/panel.html"), handlePanel);
        server.on(F("/network.html"), handleNetwork);
        server.on(F("/system.html"), handleSystem);
        server.onNotFound(handleNotFound);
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

void AWebserver::loop()
{
    if (network.link){
        if (httpd_started){
            server.handleClient();
        }
    }
}
