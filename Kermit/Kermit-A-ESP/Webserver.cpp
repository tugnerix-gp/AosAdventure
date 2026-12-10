
//#define DEBUG

#include <string.h>
#include <ESP8266WebServer.h>
#include <StreamString.h>
#include <Flags.h>
#include "Modules.h"
#include "Network.h"



AWebserver webserver;

ESP8266WebServer server(HTTPD_PORT);


static void print_header(StreamString &client)
{
    webserver.print_header(client, network.hostname.c_str());
    client.PRINT(
        "<a href='/info.html'><b>Info</b></a>\n"
        "<a href='/graph.html'><b>Graph</b></a>\n"
        "<a href='/panel.html'><b>Panel</b></a>\n"
        "<a href='/app.html'><b>Application</b></a>\n"
        );
    webserver.print_menu(client);
}

static void print_info(StreamString &client)
{
    webserver.print_info(
        client,
        String(hcom.sensor.temperature_1).c_str(),
        String(hcom.get_pressure_hPa()).c_str(),
        String(hcom.altitude).c_str(),
        String(hcom.sensor.temperature_2).c_str(),
        String(hcom.sensor.humidity).c_str(),
        String(hcom.sensor.light_1).c_str()
        );
    webserver.print_info_ext(
        client,
        String(hcom.sensor.light_2).c_str(),
        String(hcom.sensor.rain).c_str(),
        String(hcom.sensor.wind).c_str()
        );
    webserver.print_info_end(client);
}


static void print_panel(StreamString &client)
{
    webserver.print_panel(client);
    webserver.print_relay0(client, relay.get(RELAY_0));
    webserver.print_panel_end(client);
}


static void print_system(StreamString &client)
{
    time_t now;
    tm tm;
    char buf[32];
    time(&now);
    localtime_r(&now, &tm);
    webserver.print_system(client, VERSION_STR, BOARD_NAME);
    strftime(buf, sizeof(buf), DATE_PATTERN_WEB, &tm);
    webserver.print_date(client, buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_WEB, &tm);
    webserver.print_time(client, buf);
    webserver.print_mem_info(client, panel.freeStack(), panel.freeHeap());
    webserver.print_syslog_level(client, settings.app.syslog_level);
    webserver.print_save_settings(client);
    webserver.print_reset(client);
    webserver.print_eeprom(client);
    webserver.print_sdcard(client, sdcard.mounted);
    webserver.print_system_end(client);

// Sensor Info
    client.PRINT_LN("<b>Sensor</b>\n"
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
}


static void handleInfo()
{
    StreamString client;
    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    print_info(client);
    webserver.print_footer(client);
    server.send(200, "text/html", client.c_str());
}

static void handleGraph()
{
    StreamString client;

    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            if (webserver.handle_graph(param, value, true));
            else DEBUGP_LN("inval param!");
        }
    } else {
        time_t now;
        tm tm;
        time(&now);
        localtime_r(&now, &tm);
        webserver.graph_year = tm.tm_year + 1900;
        webserver.graph_month = tm.tm_mon + 1;
        webserver.graph_day = tm.tm_mday;
    }

    client.reserve(5000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    webserver.print_graph(client, true);
    webserver.print_footer(client);
    server.send(200, "text/html", client.c_str());
}

static void handleDrawGraph()
{
    String out;
    out.reserve(10000);  // Preallocate a large chunk to avoid memory fragmentation
    webserver.drawGraph(out, sdcard.mounted);
    server.send(200, "image/svg+xml", out);
}

static void handlePanel()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            if (param.compareTo(F("relay0")) == 0) {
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
    print_panel(client);
    webserver.print_footer(client);
    server.send(200, "text/html", client.c_str());
}

static void handleApp()
{
    StreamString client;
    if (server.method() == HTTP_POST){
        for (uint8_t i = 0; i < server.args(); i++) {
            String param = server.argName(i);
            String value = server.arg(i);
            if (webserver.handle_application(param, value, settings.app));
            else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(10000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    webserver.print_application(client, settings.app);
    webserver.print_footer(client);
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
            if (webserver.handle_network(param, value));
            else if (webserver.handle_clients(param, value, clients_net));
            else if (webserver.handle_wifi(param, value));
            else if (param.compareTo(F("wifi")) == 0) {
                if (value.compareTo(F("scan")) == 0) {
                    PrintWifiInfo = true;
                }
            } else DEBUGP_LN("inval param!");
        }
    }
    client.reserve(10000);  // Preallocate a large chunk to avoid memory fragmentation
    print_header(client);
    if (PrintWifiInfo){
        webserver.print_wifi_scan(client);
    } else {
        webserver.print_network(client);
        webserver.print_clients(client, clients_net);
        webserver.print_wifi(client);
        webserver.print_footer(client);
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
                settings.app.syslog_level = value.toInt();
            } else if (param.compareTo(F("save")) == 0) {
                if (value.compareTo(F("all")) == 0) {
                    settings.write();
                }
            } else if (param.compareTo(F("default")) == 0) {
                if (value.compareTo(F("all")) == 0) {
                    settings.set_default();
                }
            }
            if (param.compareTo(F("system")) == 0) {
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
        webserver.print_sd_info(client, sdcard);
    } else {
        print_system(client);
        webserver.print_footer(client);
    }
    server.send(200, "text/html", client.c_str());
    if (SystemReset){
        if (!hcom.push_event(HCOM_EV_RESET)){
            // reset without reseting the sensor board
            error.reset();
        }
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





#define GRAPH_SCALE_FACTOR 3

void AWebserver::drawGraph(String &out, bool sdcard_mounted)
{
  file_t file;
  char line[300];
  char buffer[200];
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
  int a_light2 = 0;
  int a_rain = 0;
  int a_wind = 0;
  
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
  int b_light2 = 0;
  int b_rain = 0;
  int b_wind = 0;

  int light1[GRAPH_SCALE_FACTOR] = {0};
  int light2[GRAPH_SCALE_FACTOR] = {0};
  int rain[GRAPH_SCALE_FACTOR] = {0};
  int wind[GRAPH_SCALE_FACTOR] = {0};
  int wind_max = 0;
  
  char *token;

  String path;
  enum GRAPH_READ_STATE graph_read_state;
  uint16_t line_count = 0;

  
  out += "<svg xmlns='http://www.w3.org/2000/svg' version='1.1' width='740' height='420'>\n";
  out += "<rect width='740' height='420' fill='rgb(245, 245, 245)' stroke-width='4' stroke='rgb(0,0,0)' />\n";
  out += "<g stroke='black'  stroke-width='3'>\n";
  out += "<rect x='10' y='10' width='720' height='400' fill='rgb(235, 235, 235)' stroke-width='1' stroke='grey' />\n";
  out += "<line x1='100' y1='10' x2='100' y2='410' stroke='grey' stroke-width='1'/>\n";
  out += "<line x1='190' y1='10' x2='190' y2='410' stroke='grey' stroke-width='2' />\n";
  out += "<line x1='280' y1='10' x2='280' y2='410' stroke='grey' stroke-width='1' />\n";
  out += "<line x1='370' y1='10' x2='370' y2='410' stroke='grey' stroke-width='3' />\n";
  out += "<line x1='460' y1='10' x2='460' y2='410' stroke='grey' stroke-width='1' />\n";
  out += "<line x1='550' y1='10' x2='550' y2='410' stroke='grey' stroke-width='2'/>\n";
  out += "<line x1='640' y1='10' x2='640' y2='410' stroke='grey' stroke-width='1'/>\n";


  switch (graph_sel)
  {
  case TEMPERATURE1:
  case TEMPERATURE2:
      out += "<line x1='10' y1='60' x2='730' y2='60' stroke='grey' stroke-width='1'/>\n";
      out += "<line x1='10' y1='110' x2='730' y2='110' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='160' x2='730' y2='160' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='210' x2='730' y2='210' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='260' x2='730' y2='260' stroke='black' stroke-width='3' />\n";
      out += "<line x1='10' y1='310' x2='730' y2='310' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='360' x2='730' y2='360' stroke='grey' stroke-width='1' />\n";
      break;
  case PRESSURE:
      out += "<line x1='10' y1='60' x2='730' y2='60' stroke='grey' stroke-width='1'/>\n";
      out += "<line x1='10' y1='110' x2='730' y2='110' stroke='grey' stroke-width='2' />\n";
      out += "<line x1='10' y1='160' x2='730' y2='160' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='210' x2='730' y2='210' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='260' x2='730' y2='260' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='310' x2='730' y2='310' stroke='grey' stroke-width='2' />\n";
      out += "<line x1='10' y1='360' x2='730' y2='360' stroke='grey' stroke-width='1' />\n";
      break;
  case ALTITUDE:
      out += "<line x1='10' y1='60' x2='730' y2='60' stroke='grey' stroke-width='1'/>\n";
      out += "<line x1='10' y1='110' x2='730' y2='110' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='160' x2='730' y2='160' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='210' x2='730' y2='210' stroke='black' stroke-width='3' />\n";
      out += "<line x1='10' y1='260' x2='730' y2='260' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='310' x2='730' y2='310' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='360' x2='730' y2='360' stroke='grey' stroke-width='1' />\n";
      break;
  case HUMIDITY:
  case LIGHT1:
  case LIGHT2:
  case RAIN:
  case WIND:
      out += "<line x1='10' y1='50' x2='730' y2='50' stroke='grey' stroke-width='1'/>\n";
      out += "<line x1='10' y1='90' x2='730' y2='90' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='130' x2='730' y2='130' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='170' x2='730' y2='170' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='210' x2='730' y2='210' stroke='grey' stroke-width='2' />\n";
      out += "<line x1='10' y1='250' x2='730' y2='250' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='290' x2='730' y2='290' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='330' x2='730' y2='330' stroke='grey' stroke-width='1' />\n";
      out += "<line x1='10' y1='370' x2='730' y2='370' stroke='grey' stroke-width='1' />\n";
      break;
  default:
      break;
  }
     
  if (!sdcard_mounted) goto error1;

  path += String(graph_year) + "/" +
      String(graph_month) + "/" +
      String(graph_day) + ".csv";
  
  if (!file.open(path.c_str(), O_RDONLY)) {
        goto error1;
  }


  // read Header
  readline(&file, line, sizeof(line), &len);
  DEBUGP_VAR_LN(line);    

 
  while (false == readline(&file, line, sizeof(line), &len)) {
      if (len != 0){
          DEBUGP_VAR_LN(line);
          if (++line_count % 25 == 0) {
            yield();
          }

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
              token = strtok(NULL, ";");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_LIGHT2;
              b_light2 = strtol(token, NULL, 10);
              token = strtok(NULL, ";");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_RAIN;
              b_rain = strtol(token, NULL, 10);
              token = strtok(NULL, ";");
          } else { goto invalid_line_error; }
          if(token != NULL) {
              graph_read_state = RD_STATE_WIND;
              b_wind = strtol(token, NULL, 10);
          } else { goto invalid_line_error; }

      invalid_line_error:          
          if (graph_read_state != RD_STATE_WIND){
              DEBUGP("Draw Graph: Invalid line read, state = ");
              DEBUGP_VAR_LN(graph_read_state);
              continue;
          }
          
          int scale = idx % GRAPH_SCALE_FACTOR;
          light1[scale] = b_light1;
          light2[scale] = b_light2;
          rain[scale] = b_rain;
          wind[scale] = b_wind;
          if (b_wind > wind_max) wind_max = b_wind;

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
              a_light2 = b_light2;
              a_rain = b_rain;
              a_wind = b_wind;
          } else  if (scale == GRAPH_SCALE_FACTOR - 1){
              // Mittelwerde bilden
              int sum_light1 = 0;
              int sum_light2 = 0;
              int sum_rain = 0;
              int sum_wind = 0;
              for (int i = 0; i < GRAPH_SCALE_FACTOR; ++i){
                  sum_light1 += light1[i];
                  sum_light2 += light2[i];
                  sum_rain += rain[i];
                  sum_wind += wind[i];
              }
              b_light1 = sum_light1 / GRAPH_SCALE_FACTOR;
              b_light2 = sum_light2 / GRAPH_SCALE_FACTOR;
              b_rain = sum_rain / GRAPH_SCALE_FACTOR;

#if 0 // set to 0 for max or 1 for average             
              b_wind = sum_wind / GRAPH_SCALE_FACTOR;
#else
              b_wind = wind_max;
              wind_max = 0;
#endif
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
                  
                  out += buffer;
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case PRESSURE:
              {
                  sprintf(buffer, "<line x1='%d' y1='%ld' x2='%d' y2='%ld' stroke='green'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          400 - ((a_p_int - 85000) / 50) + 10,  // 850 - 1050 hPa = 0 - 400 Pixel
                          (b_hour * 30) + (b_minute/2) + 10,
                          400 - ((b_p_int - 85000) / 50) + 10
                      );
                  out += buffer;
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
                  out += buffer;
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
                  out += buffer;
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
                  
                  out += buffer;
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
                  out += buffer;
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case LIGHT2:
              {
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='orange'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          a_light2 * 25 / 64 + 10, // 25 / 64 = 400 / 1024 
                          (b_hour * 30) + (b_minute/2) + 10,
                          b_light2 * 25 / 64 + 10
                      );
                  out += buffer;
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case RAIN:
              {
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='blue'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          a_rain * 25 / 64 + 10, // 25 / 64 = 400 / 1024 
                          (b_hour * 30) + (b_minute/2) + 10,
                          b_rain * 25 / 64 + 10
                      );
                  out += buffer;
                  DEBUGP_VAR_LN(buffer);
              }
              break;
              case WIND:
              {
                  sprintf(buffer, "<line x1='%d' y1='%d' x2='%d' y2='%d' stroke='green'/>\n",
                          (a_hour * 30) + (a_minute/2) + 10,
                          400 - a_wind * 25 / 64 + 10, // 25 / 64 = 400 / 1024 
                          (b_hour * 30) + (b_minute/2) + 10,
                          400 - b_wind * 25 / 64 + 10
                      );
                  out += buffer;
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
              a_light2 = b_light2;
              a_rain = b_rain;
              a_wind = b_wind;
          } else {
              // Werte werden ignoriert oder Mittelwert gebildet 
          }
          
          ++idx;
      } else {
          DEBUGP_LN("Draw Graph: Line with length 0");
      }
  }
  
  file.close();

error1:
  
  out += "</g>\n</svg>\n";
  return;
}


void AWebserver::setup()
{
    if (Flags::get(basic_net.flags, SERVER_FLAG_WEB_ON))
    {
        server.on(F("/"), handleInfo);
        server.on(F("/info.html"), handleInfo);
        server.on(F("/graph.html"), handleGraph);
        server.on(F("/img.svg"), handleDrawGraph);
        server.on(F("/panel.html"), handlePanel);
        server.on(F("/app.html"), handleApp);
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
