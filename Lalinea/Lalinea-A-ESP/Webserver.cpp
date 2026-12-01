
//#define DEBUG

#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <StreamString.h>
#include <Flags.h>
#include "Modules.h"
#include "HostCom.h"
#include "Network.h"


AWebserver webserv;

ESP8266WebServer server(TCP_HTTP_PORT);


static void print_header(StreamString &client)
{
    webserv.print_header(client, network.hostname.c_str());
    client.PRINT(
        "<a href='/info.html'><b>Info</b></a>\n"
        "<a href='/manual.html'><b>Manual</b></a>\n"
        "<a href='/lfr.html'><b>LFR</b></a>\n"
        );
    webserv.print_menu(client);
}


static void print_info(StreamString &client)
{
    client.PRINT_LN("<script>\n"
                    "function start() {\n"
                    "post('info.html', 'start', 'click');\n"
                    "}\n"
                    "function stop() {\n"
                    "post('info.html', 'stop', 'click');\n"
                    "}\n"
                    "</script>");

    client.PRINT_LN("<b>Info</b>\n"
                    "<p><table>"
                    "<tr>"
                    "<td><button type='button' onclick='start()'>Start</button></td>"
                    "<td><button type='button' onclick='stop()'>Stop</button></td>"
                    "</tr>"
                    "</table></p>");
}


static void print_manual(StreamString &client)
{
    client.PRINT_LN("<script>\n"
                    "function start_man() {\n"
                    "post('manual.html', 'start_man', 'click');\n"
                    "}\n"
                    "function stop_man() {\n"
                    "post('manual.html', 'stop_man', 'click');\n"
                    "}\n"
                    "function left() {\n"
                    "post('manual.html', 'left', 'click');\n"
                    "}\n"
                    "function right() {\n"
                    "post('manual.html', 'right', 'click');\n"
                    "}\n"
                    "function forward() {\n"
                    "post('manual.html', 'forward', 'click');\n"
                    "}\n"
                    "function backward() {\n"
                    "post('manual.html', 'backward', 'click');\n"
                    "}\n"
                    "function stop() {\n"
                    "post('manual.html', 'stop', 'click');\n"
                    "}\n"
                    "function forward_left() {\n"
                    "post('manual.html', 'forward_left', 'click');\n"
                    "}\n"
                    "function forward_right() {\n"
                    "post('manual.html', 'forward_right', 'click');\n"
                    "}\n"
                    "function backward_left() {\n"
                    "post('manual.html', 'backward_left', 'click');\n"
                    "}\n"
                    "function backward_right() {\n"
                    "post('manual.html', 'backward_right', 'click');\n"
                    "}\n"
                    "</script>");


    client.PRINT("<b>Manual</b>\n"
                 "<p><table>"
                 "<tr><td>Encoder Cnt 1</td>"
                 "<td>");
    client.PRINT_VAR(hcom.sensor.encoder_counter_1);
    client.PRINT("</td></tr>"
                    "<tr><td>Encoder Cnt 2</td>"
                    "<td>");
    client.PRINT_VAR(hcom.sensor.encoder_counter_2);
    client.PRINT("</td></tr>"
                    "<tr><td>Distance</td>"
                    "<td>");
    client.PRINT_VAR(hcom.sensor.distance);
    client.PRINT("</td></tr>"
                    "<tr><td>Line</td>"
                    "<td>");
    client.PRINT_VAR(hcom.sensor.line);
    client.PRINT_LN("</td></tr>"
                    "</table></p>"
                    "<p><table>"
                    "<tr>"
                    "<td><button type='button' onclick='start_man()'>Start</button></td>"
                    "<td><button type='button' onclick='stop_man()'>Stop</button></td>"
                    "</tr>"
                    "</table></p>"
                    "<p><table>"
                    "<tr>"
                    "<td><button type='button' onclick='forward_left()'>For Left</button></td>"
                    "<td><button type='button' onclick='forward()'>Forward</button></td>"
                    "<td><button type='button' onclick='forward_right()'>For Right</button></td>"
                    "</tr>"
                    "<tr>"
                    "<td><button type='button' onclick='left()'>Left</button></td>"
                    "<td><button type='button' onclick='stop()'>Stop</button></td>"
                    "<td><button type='button' onclick='right()'>Right</button></td></tr>"
                    "<tr>"
                    "<td><button type='button' onclick='backward_left()'>Back Left</button></td>"
                    "<td><button type='button' onclick='backward()'>Backward</button></td>"
                    "<td><button type='button' onclick='backward_right()'>Back Right</button></td>"
                    "</tr>"
                    "</table></p>");
}


static void print_lfr(StreamString &client)
{
    client.PRINT_LN("<script>\n"
                   "function get() {\n"
                   "post('lfr.html', 'get', 'all');\n"
                   "}\n"
                   "function put() {\n"
                   "post('lfr.html', 'put', 'all');\n"
                   "}\n"
                   "function save() {\n"
                   "post('lfr.html', 'save', 'all');\n"
                   "}\n"
                   "</script>");


    client.PRINT_LN("<b>LFR</b>\n");
    
// Servo correctur
    client.PRINT("<p><table>\n"
                 "<tr>\n"
                 "<form method='POST' action='/lfr.html'>\n"
                 "<td><label for='servo_corr'>Servo Corr</label></td>\n"
                 "<td><input type='number' id='servo_corr' name='servo_corr' value='");
    client.PRINT_VAR(appset.lfr.servo_corr);
    client.PRINT("'></td>\n</form>\n</tr>"
                 "<tr>\n"
                 "<form method='POST' action='/lfr.html'>\n"
                 "<td><label for='man_speed'>MAN Speed</label></td>\n"
                 "<td><input type='number' id='man_speed' name='man_speed' value='");
    client.PRINT_VAR(appset.lfr.man_speed);
    client.PRINT("'></td>\n</form>\n</tr>"
                 "<tr>\n"
                 "<form method='POST' action='/lfr.html'>\n"
                 "<td><label for='lfr_speed'>LFR Speed</label></td>\n"
                 "<td><input type='number' id='lfr_speed' name='lfr_speed' value='");
    client.PRINT_VAR(appset.lfr.lfr_speed);
    client.PRINT("'></td>\n</form>\n</tr>"
                 "<tr>\n"
                 "<form method='POST' action='/lfr.html'>\n"
                 "<td><label for='kp'>Kp</label></td>\n"
                 "<td><input type='number' id='kp' name='kp' value='");
    client.PRINT_VAR(appset.lfr.Kp);
    client.PRINT("'></td>\n</form>\n</tr>"
                 "<tr>\n"
                 "<form method='POST' action='/lfr.html'>\n"
                 "<td><label for='ki'>Ki</label></td>\n"
                 "<td><input type='number' id='ki' name='ki' value='");
    client.PRINT_VAR(appset.lfr.Ki);
    client.PRINT("'></td>\n</form>\n</tr>"
                 "<tr>\n"
                 "<form method='POST' action='/lfr.html'>\n"
                 "<td><label for='kd'>Kd</label></td>\n"
                 "<td><input type='number' id='kd' name='kd' value='");
    client.PRINT_VAR(appset.lfr.Kd);
    client.PRINT_LN("'></td>\n</form>\n</tr>"
                    "<tr>"
                    "<td>Settings</td>"
                    "<td><button type='button' onclick='get()'>Get</button>"
                    "<button type='button' onclick='put()'>Put</button>"
                    "<button type='button' onclick='save()'>Save</button></td>"
                    "</tr>"
                    "</table></p>");
}


static void handleInfo()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            if (param.compareTo(F("start")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_START_LFR);
                }
            } else if (param.compareTo(F("stop")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_STOP_LFR);
                }
            } else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    print_info(client);
    webserv.print_footer(client);
    server.send(200, "text/html", client.c_str());
}

static void handleManual()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            if (param.compareTo(F("start_man")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_START_MAN);
                }
            } else if (param.compareTo(F("stop_man")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_STOP_MAN);
                }
            } else if (param.compareTo(F("forward")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_FORWARD);
                }
            } else if (param.compareTo(F("backward")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_BACKWARD);
                }
            } else if (param.compareTo(F("left")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_LEFT);
                }
            } else if (param.compareTo(F("right")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_RIGHT);
                }
            } else if (param.compareTo(F("stop")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_STOP);
                }
            } else if (param.compareTo(F("forward_left")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_FORWARD_LEFT);
                }
            } else if (param.compareTo(F("forward_right")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_FORWARD_RIGHT);
                }
            } else if (param.compareTo(F("backward_left")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_BACKWARD_LEFT);
                }
            } else if (param.compareTo(F("backward_right")) == 0) {
                if (value.compareTo(F("click")) == 0) {
                    hostcom.send_com(HCOM_COM_BACKWARD_RIGHT);
                }
            } else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    print_manual(client);
    webserv.print_footer(client);
    server.send(200, "text/html", client.c_str());
}

static void handleLFR()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            if (param.compareTo(F("servo_corr")) == 0) {
                appset.lfr.servo_corr = value.toInt();
            } else if (param.compareTo(F("man_speed")) == 0) {
                appset.lfr.man_speed = value.toInt();
            } else if (param.compareTo(F("lfr_speed")) == 0) {
                appset.lfr.lfr_speed = value.toInt();
            } else if (param.compareTo(F("kp")) == 0) {
                appset.lfr.Kp = value.toInt();
            } else if (param.compareTo(F("ki")) == 0) {
                appset.lfr.Ki = value.toInt();
            } else if (param.compareTo(F("kd")) == 0) {
                appset.lfr.Kd = value.toInt();
            } else if (param.compareTo(F("get")) == 0) {
                if (value.compareTo(F("all")) == 0) {
                    hostcom.send_com(HCOM_COM_GET_SETTINGS);
                }
            } else if (param.compareTo(F("put")) == 0) {
                if (value.compareTo(F("all")) == 0) {
                    hcom.put_lfr_settings();
                }
            } else if (param.compareTo(F("save")) == 0) {
                if (value.compareTo(F("all")) == 0) {
                    hostcom.send_com(HCOM_COM_SAVE_SETTINGS);
                }
            } else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    print_lfr(client);
    webserv.print_footer(client);
    server.send(200, "text/html", client.c_str());
}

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
                appset.syslog_level = value.toInt();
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
                    for(int i = 0; i < 5; ++i){
                        if (hostcom.send_com(HCOM_COM_EEPROM_CLEAR)) break;
                        delay(100);
                    }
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
        webserv.print_syslog_level(client, appset.syslog_level);
        webserv.print_save_settings(client);
        webserv.print_reset(client);
        webserv.print_eeprom(client);
        webserv.print_sdcard(client, sdcard.mounted);
        webserv.print_system_end(client);
        // Controllerr Info
        client.PRINT_LN("<b>Controller</b>\n"
                        "<p><table>");
        client.PRINT("<tr><td>Version</td><td>");
        client.PRINT_VAR(hcom.sysinfo.version);
        client.PRINT_LN("</td></tr>");
        client.PRINT("<tr><td>Hardware</td><td>");
        client.PRINT_VAR(hcom.sysinfo.hardware);
        client.PRINT_LN("</td></tr>");
        client.PRINT("<tr><td>Free Stack</td><td>");
        client.PRINT_VAR(hcom.meminfo.free_stack);
        client.PRINT_LN("</td></tr>");
        client.PRINT_LN("</table></p>");

        webserv.print_footer(client);
    }
    server.send(200, "text/html", client.c_str());
    if (SystemReset){
        for(int i = 0; i < 5; ++i){
            if (hostcom.send_com(HCOM_COM_RESET)) break;
            delay(100);
        }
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
        server.on(F("/manual.html"), handleManual);
        server.on(F("/lfr.html"), handleLFR);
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
