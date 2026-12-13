/*
 * Webserver.cpp
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

/*
  Web Server

 A simple web server that shows the value of the analog input pins.
 using an Arduino Wiznet Ethernet shield.

 Circuit:
 * Ethernet shield attached to pins 10, 11, 12, 13
 * Analog inputs attached to pins A0 through A5 (optional)

 created 18 Dec 2009
 by David A. Mellis
 modified 9 Apr 2012
 by Tom Igoe

 */

//#define DEBUG

#include <Flags.h>
#include <BasicNetSettings.h>
#include <ClientsNetSettings.h>
#include <avr/wdt.h>
#include "Moduls.h"

Webserver webserver;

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
    EthernetClient client = server.available();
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
                            print_info_A(client);
                            break;
                        } else if (ressource.compareTo(F("/graph.html")) == 0) {
                            struct tm now = mosrtc.getDateTime();
                            graph_year = mosrtc.year(&now);
                            graph_month = mosrtc.month(&now);
                            graph_day = mosrtc.day(&now);
                            print_graph_A(client);
                            break;
                        } else if (ressource.compareTo(F("/panel.html")) == 0) {
                            print_panel_A(client);
                            break;
                        } else if (ressource.compareTo(F("/app.html")) == 0) {
                            print_app_A(client);
                            break;
                        } else if (ressource.compareTo(F("/network.html")) == 0) {
                            print_network_A(client);
                            break;
                        } else if (ressource.compareTo(F("/system.html")) == 0) {
                            print_system_A(client);
                            break;
                        } else if (ressource.compareTo(F("/img.svg")) == 0) {
                            drawGraph(client, sdcard.mounted);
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

                        // POST is for info not handled!
                        // 404 is printed!
                        if (ressource.compareTo(F("/graph.html")) == 0) {
                            if (handle_graph(param, value, false));
                            else DEBUGP_LN("inval param!");
                            print_graph_A(client);
                            break;
                        } else if (ressource.compareTo(F("/panel.html")) == 0) {
                            if (param.compareTo(F("relay0")) == 0) {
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
                        } else if (ressource.compareTo(F("/app.html")) == 0) {
                            if (handle_application(param, value, settings.app));
                            else DEBUGP_LN("inval param!");
                            print_app_A(client);
                            break;
                        } else if (ressource.compareTo(F("/network.html")) == 0) {
                            if (handle_network(param, value));
                            else if (handle_clients(param, value, clients_net));
                            else DEBUGP_LN("inval param!");
                            print_network_A(client);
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
                            }  else DEBUGP_LN("inval param!");
                            
                            if (PrintSDCardInfo){
                                print_sd_info_A(client);
                            } else {
                                print_system_A(client);
                            }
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
        "<a href='/graph.html'><b>Graph</b></a>\n"
        "<a href='/panel.html'><b>Panel</b></a>\n"
        "<a href='/app.html'><b>Application</b></a>\n"
        );
    print_menu(client);
}

void Webserver::print_info_A(EthernetClient &client)
{
    print_header_A(client);
    print_info(
        client,
        String(barometer.get_temperature()).c_str(),
        String(barometer.get_pressure_hPa()).c_str(),
        String(barometer.get_altitude()).c_str(),
        String(humidity.get_temperature()).c_str(),
        String(humidity.get_humidity()).c_str(),
        String(analogRead(LIGHT_SENSOR_1)).c_str()
        );
    print_info_end(client);
    print_footer(client);
}

void Webserver::print_graph_A(EthernetClient &client)
{
    print_header_A(client);
    print_graph(client, false);
    print_footer(client);
}


void Webserver::print_panel_A(EthernetClient &client)
{
    print_header_A(client);
    print_panel(client);
    print_relay0(client, relay.get(RELAY_0));
    print_relay1(client, relay.get(RELAY_1));

    client.PRINT_LN("<tr></td></tr><tr><td>Button</td><td>");
    if (panel.button_state_pressed == true) {
        client.PRINT_LN("pressed");
    } else {
        client.PRINT_LN("released");
    }
    client.PRINT_LN("</td></tr>");
    print_panel_end(client);
    print_footer(client);
}


void Webserver::print_app_A(EthernetClient &client)
{
    print_header_A(client);
    print_application(client, settings.app);
    print_footer(client);
}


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
    print_syslog_level(client, settings.app.syslog_level);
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



#define GRAPH_SCALE_FACTOR 4

void Webserver::drawGraph(Print &client, bool sdcard_mounted)
{
  file_t file;
  char line[200];
  char buffer[100];
  int len = 0;
  int idx = 0;

  int a_hour = 0;
  int a_minute = 0;
  int a_t1_int = 0;
  int a_t1_dec = 0;
  long a_p_int = 0;
  int a_alt_int = 0;
  int a_alt_dec = 0;
  int a_hum_int = 0;
  int a_hum_dec = 0;
  int a_t2_int = 0;
  int a_t2_dec = 0;
  int a_light1 = 0;
  
  int b_hour = 0;
  int b_minute = 0;
  int b_t1_int = 0;
  int b_t1_dec = 0;
  long b_p_int = 0;
  int b_alt_int = 0;
  int b_alt_dec = 0;
  int b_hum_int = 0;
  int b_hum_dec = 0;
  int b_t2_int = 0;
  int b_t2_dec = 0;
  int b_light1 = 0;

  int light1[GRAPH_SCALE_FACTOR] = {0};
  char *token;
  String path;
  enum GRAPH_READ_STATE graph_read_state;

    // send a standard http response header
  // the connection will be closed after completion of the response
  client.PRINT("HTTP/1.1 200 OK\r\n"
               "Content-Type: image/svg+xml\r\n"
               "Cache-Control: no-cache, no-store, must-revalidate\r\n"
               "Connection: close\r\n"
               "\r\n");

  client.PRINT("<svg xmlns='http://www.w3.org/2000/svg' version='1.1' width='740' height='420'>\n");
  client.PRINT("<rect width='740' height='420' fill='rgb(245, 245, 245)' stroke-width='4' stroke='black' />\n");
  client.PRINT("<g stroke='black'  stroke-width='3'>\n");
  client.PRINT("<rect x='10' y='10' width='720' height='400' fill='rgb(235, 235, 235)' stroke-width='1' stroke='grey' />\n");
  client.PRINT("<line x1='100' y1='10' x2='100' y2='410' stroke='grey' stroke-width='1'/>\n");
  client.PRINT("<line x1='190' y1='10' x2='190' y2='410' stroke='grey' stroke-width='2' />\n");
  client.PRINT("<line x1='280' y1='10' x2='280' y2='410' stroke='grey' stroke-width='1' />\n");
  client.PRINT("<line x1='370' y1='10' x2='370' y2='410' stroke='grey' stroke-width='3' />\n");
  client.PRINT("<line x1='460' y1='10' x2='460' y2='410' stroke='grey' stroke-width='1' />\n");
  client.PRINT("<line x1='550' y1='10' x2='550' y2='410' stroke='grey' stroke-width='2'/>\n");
  client.PRINT("<line x1='640' y1='10' x2='640' y2='410' stroke='grey' stroke-width='1'/>\n");


  switch (graph_sel)
  {
  case TEMPERATURE1:
  case TEMPERATURE2:
      client.PRINT("<line x1='10' y1='60' x2='730' y2='60' stroke='grey' stroke-width='1'/>\n");
      client.PRINT("<line x1='10' y1='110' x2='730' y2='110' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='160' x2='730' y2='160' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='210' x2='730' y2='210' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='260' x2='730' y2='260' stroke='black' stroke-width='3' />\n");
      client.PRINT("<line x1='10' y1='310' x2='730' y2='310' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='360' x2='730' y2='360' stroke='grey' stroke-width='1' />\n");
      break;
  case PRESSURE:
      client.PRINT("<line x1='10' y1='60' x2='730' y2='60' stroke='grey' stroke-width='1'/>\n");
      client.PRINT("<line x1='10' y1='110' x2='730' y2='110' stroke='grey' stroke-width='2' />\n");
      client.PRINT("<line x1='10' y1='160' x2='730' y2='160' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='210' x2='730' y2='210' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='260' x2='730' y2='260' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='310' x2='730' y2='310' stroke='grey' stroke-width='2' />\n");
      client.PRINT("<line x1='10' y1='360' x2='730' y2='360' stroke='grey' stroke-width='1' />\n");
      break;
  case ALTITUDE:
      client.PRINT("<line x1='10' y1='60' x2='730' y2='60' stroke='grey' stroke-width='1'/>\n");
      client.PRINT("<line x1='10' y1='110' x2='730' y2='110' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='160' x2='730' y2='160' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='210' x2='730' y2='210' stroke='black' stroke-width='3' />\n");
      client.PRINT("<line x1='10' y1='260' x2='730' y2='260' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='310' x2='730' y2='310' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='360' x2='730' y2='360' stroke='grey' stroke-width='1' />\n");
      break;
  case HUMIDITY:
  case LIGHT1:
      client.PRINT("<line x1='10' y1='50' x2='730' y2='50' stroke='grey' stroke-width='1'/>\n");
      client.PRINT("<line x1='10' y1='90' x2='730' y2='90' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='130' x2='730' y2='130' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='170' x2='730' y2='170' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='210' x2='730' y2='210' stroke='grey' stroke-width='2' />\n");
      client.PRINT("<line x1='10' y1='250' x2='730' y2='250' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='290' x2='730' y2='290' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='330' x2='730' y2='330' stroke='grey' stroke-width='1' />\n");
      client.PRINT("<line x1='10' y1='370' x2='730' y2='370' stroke='grey' stroke-width='1' />\n");
      break;
  default:
      break;
  }
     
  if (!sdcard_mounted) goto error1;

  path = String(graph_year) + "/" +
      String(graph_month) + "/" +
      String(graph_day) + ".csv";
  
  if (!file.open(path.c_str(), O_RDONLY)) {
      DEBUGP("Error open: ");
      DEBUGP_VAR_LN(path);
      goto error1;
  }


  // read Header
  readline(&file, line, sizeof(line), &len);
  DEBUGP_VAR_LN(line);    

  while (false == readline(&file, line, sizeof(line), &len)) {
      if (len != 0){
          DEBUGP_VAR_LN(line);
          MOS_WDT_RESET();
          graph_read_state = RD_STATE_NONE;
          
          token = strtok(line, ":");

          if(token != NULL) {
              graph_read_state = RD_STATE_HOUR;
              b_hour = strtol(token, NULL, 10);
              token = strtok(NULL, ";");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_MINUTE;
              b_minute = strtol(token, NULL, 10);
              token = strtok(NULL, ".");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_T1_INT;
              bool is_neg = (token[0] == '-'); // Merken, ob ein Minuszeichen davor steht!
              b_t1_int = strtol(token, NULL, 10);
              token = strtok(NULL, ";");
              if(token != NULL) {
                  graph_read_state = RD_STATE_T1_DEC;
                  b_t1_dec = strtol(token, NULL, 10);
                  if (is_neg) {
                      b_t1_dec = -b_t1_dec; // Nachkommastelle auch negativ machen!
                  }
                  token = strtok(NULL, ".");
              } else { goto invalid_line_error; }
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_P_INT;
              b_p_int = strtol(token, NULL, 10);
              token = strtok(NULL, ";");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_P_DEC;
              //b_p_dec = strtol(token, NULL, 10);
              token = strtok(NULL, ".");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_ALT_INT;
              b_alt_int = strtol(token, NULL, 10);
              token = strtok(NULL, ";");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_ALT_DEC;
              b_alt_dec = strtol(token, NULL, 10);
              token = strtok(NULL, ".");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_HUM_INT;
              b_hum_int = strtol(token, NULL, 10);
              token = strtok(NULL, ";");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_HUM_DEC;
              b_hum_dec = strtol(token, NULL, 10);
              token = strtok(NULL, ".");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_T2_INT;
              b_t2_int = strtol(token, NULL, 10);
              bool is_neg = (token[0] == '-'); // Merken, ob ein Minuszeichen davor steht!
              token = strtok(NULL, ";");
              if(token != NULL) {
                  graph_read_state = RD_STATE_T2_DEC;
                  b_t2_dec = strtol(token, NULL, 10);
                  if (is_neg) {
                      b_t2_dec = -b_t2_dec; // Nachkommastelle auch negativ machen!
                  }
                  token = strtok(NULL, ";");
              } else { goto invalid_line_error; }
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_LIGHT1;
              b_light1 = strtol(token, NULL, 10);
          } else { goto invalid_line_error; }

      invalid_line_error:          
          if (graph_read_state != RD_STATE_LIGHT1){
              DEBUGP("Draw Graph: Invalid line read, state = ");
              DEBUGP_VAR_LN(graph_read_state);
              continue;
          }

          int scale = idx % GRAPH_SCALE_FACTOR;
          light1[scale] = b_light1;

          if (idx == 0){
              a_hour = b_hour;
              a_minute = b_minute;
              a_t1_int = b_t1_int;
              a_t1_dec = b_t1_dec;
              a_p_int = b_p_int;
              a_alt_int = b_alt_int;
              a_alt_dec = b_alt_dec;
              a_hum_int = b_hum_int;
              a_hum_dec = b_hum_dec;
              a_t2_int = b_t2_int;
              a_t2_dec = b_t2_dec;
              a_light1 = b_light1;
          } else  if (scale == GRAPH_SCALE_FACTOR - 1){
              // Mittelwerde bilden
              int sum_light1 = 0;
              for (int i = 0; i < GRAPH_SCALE_FACTOR; ++i){
                  sum_light1 += light1[i];
              }
              b_light1 = sum_light1 / GRAPH_SCALE_FACTOR;
              
              //draw line
              switch (graph_sel)
              {
              case TEMPERATURE1:
              {
                  int a_t1 = a_t1_int * 5 + a_t1_dec / 20;
                  int b_t1 = b_t1_int * 5 + b_t1_dec / 20;

                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='red'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          250 - a_t1 + 10,
                          (b_hour * 30) + (b_minute/2) + 10,
                          250 - b_t1 + 10
                      );
                  
                  client.PRINT_VAR(buffer);
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case PRESSURE:
              {
                  int a_p, b_p;
                  // Achtung: long Werte muessen vor sprintf berechnet werden da sonst ein fehler auftritt?
                  a_p = (a_p_int - 85000L) / 50;
                  b_p = (b_p_int - 85000L) / 50;
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='green'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          400 - a_p + 10,  // 850 - 1050 hPa = 0 - 400 Pixel
                          (b_hour * 30) + (b_minute/2) + 10,
                          400 - b_p + 10
                      );
                  client.PRINT_VAR(buffer);
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case ALTITUDE:
              {
                  int a_alt, b_alt;
                  a_alt = (a_alt_int * 2) / 3;
                  b_alt = (b_alt_int * 2) / 3;
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='brown'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          200 - (a_alt) + 10,
                          (b_hour * 30) + (b_minute/2) + 10,
                          200 - (b_alt) + 10
                      );
                  client.PRINT_VAR(buffer);
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case HUMIDITY:
              {
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='blue'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          400 - (a_hum_int * 4 + a_hum_dec / 25) + 10,
                          (b_hour * 30) + (b_minute/2) + 10,
                          400 - (b_hum_int * 4 + b_hum_dec / 25) + 10
                      );
                  client.PRINT_VAR(buffer);
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case TEMPERATURE2:
              {
                  int a_t2 = a_t2_int * 5 + a_t2_dec / 20;
                  int b_t2 = b_t2_int * 5 + b_t2_dec / 20;
                  
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='red'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          250 - a_t2 + 10,
                          (b_hour * 30) + (b_minute/2) + 10,
                          250 - b_t2 + 10
                      );
                  client.PRINT_VAR(buffer);
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case LIGHT1:
              {
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='orange'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          a_light1 * 25 / 64 + 10, // 25 / 64 = 400 / 1024 
                          (b_hour * 30) + (b_minute/2) + 10,
                          b_light1 * 25 / 64 + 10
                      );
                  client.PRINT_VAR(buffer);
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              default:
                  break;
              } 

              a_hour = b_hour;
              a_minute = b_minute;
              a_t1_int = b_t1_int;
              a_t1_dec = b_t1_dec;
              a_p_int = b_p_int;
              a_alt_int = b_alt_int;
              a_alt_dec = b_alt_dec;
              a_hum_int = b_hum_int;
              a_hum_dec = b_hum_dec;
              a_t2_int = b_t2_int;
              a_t2_dec = b_t2_dec;
              a_light1 = b_light1;
          } else {
              // Werte werden ignoriert oder Mittelwert gebildet 
              DEBUGP_LN("Draw Graph: Ignore value");
          }
          
          ++idx;
      } else {
          DEBUGP_LN("Draw Graph: Line with length 0");
      }
  }
  
  file.close();

error1:
  
  client.PRINT("</g>\n</svg>\n");
  return;
}
