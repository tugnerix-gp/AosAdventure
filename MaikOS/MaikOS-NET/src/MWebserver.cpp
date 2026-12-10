
#include <Flags.h>
#include <MaikOS.h>
#include "MWebserver.h"
#include "BasicNetSettings.h"



// Select Color

// Default
#if defined APP_DEFAULT
#define COLOR_L                 "Coral"
#define COLOR_H                 "LightSeaGreen"

// Lalinea (Line Following Robot)
#elif defined APP_LALINEA
#define COLOR_L                 "LightSkyBlue"
#define COLOR_H                 "RosyBrown"

// Rudolf (LED Pixel Matrix Display)
#elif defined APP_RUDOLF
#define COLOR_L                 "GoldenRod"
#define COLOR_H                 "Gold"

// Kermit (Weather Station)
#elif defined APP_KERMIT
#define COLOR_L         	"MediumSeaGreen"
#define COLOR_H         	"LightGreen"

// Rant (Random Number Generator)
#elif defined APP_RANT
#define COLOR_L                 "DarkViolet"
#define COLOR_H                 "DeepPink"

// James (RFID Access and Time Control)
#elif defined APP_JAMES
#define COLOR_L                 "MediumAquaMarine"
#define COLOR_H                 "AquaMarine"

// Proxi (CNC/3D Printer Control)
#elif defined APP_PROXI
#define COLOR_L                 "Crimson"
#define COLOR_H                 "CornflowerBlue"

// Popcorn (PLC)
#elif defined APP_POPCORN
#define COLOR_L                 "Teal"
#define COLOR_H                 "Turquoise"

// unknown
#else
#define COLOR_L                 "Lime"
#define COLOR_H                 "Magenta"
#endif



#define FONT_L                  "Black" 
#define FONT_H                  "White" 
#if 1  // DARK MODE
#define BACKGROUND_L    	"#393939"
#define BACKGROUND_H        	"#696969"
#define FONT                    FONT_H 
#else  // LIGHT MODE
#define BACKGROUND_L    	"#E9E9E9"
#define BACKGROUND_H        	"#B9B9B9"
#define FONT                    FONT_L 
#endif


void MWebserver::print_style(Print &client)
{
    client.PRINT(
        "<style>\n"
        "body {color:" FONT ";background-color:" BACKGROUND_L
        ";font-family: 'Courier New', monospace;}\n"
        "table, th, td {border: 1px solid " COLOR_L
        "; padding: 6px; background-color:" BACKGROUND_H
        "; border-collapse: collapse;}\n"
        "a:link {color: " FONT ";text-decoration: none; padding:6px; }\n"
        "a:hover {color: " FONT "; background-color: " COLOR_H
        "; text-decoration: none; padding:6px;}\n"
        "a:visited { color: " FONT "; text-decoration: none; }\n"
        "input[type=checkbox] {transform: scale(1.5);\n}\n"
        "</style>\n"
        );

}

void MWebserver::print_script(Print &client)
{
    client.PRINT(
        "<script>\n"
        "function post(path, param, value) {\n"
        "const form = document.createElement('form');\n"
        "form.method = 'post';\n"
        "form.action = path;\n"
        "const hiddenField = document.createElement('input');\n"
        "hiddenField.type = 'hidden';\n"
        "hiddenField.name = param;\n"
        "hiddenField.value = value;\n"
        "form.appendChild(hiddenField);\n"
        "document.body.appendChild(form);\n"
        "form.submit();\n"
        "}\n"
        "</script>\n"
        );
}

void MWebserver::print_http_ok(Print &client)
{
    client.PRINT(
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Cache-Control: no-cache, no-store, must-revalidate\r\n"
        "Connection: close\r\n"
        "\r\n"  // !HTTP Header musst end with an empty line!
        );
}

void MWebserver::print_http_404(Print &client)
{
    client.PRINT(
        "HTTP/1.1 404 Not Found\r\n"
        "Content-Type: text/plain\r\n"
        "Connection: close\r\n"
        "\r\n"  // !HTTP Header musst end with an empty line!
        );
}

void MWebserver::print_header(Print &client, const char *host_name)
{
    client.PRINT(
        "<!DOCTYPE HTML>\n"
        "<html>\n"
        "<head>\n"
        );
    print_style(client);
    print_script(client);
    client.PRINT(
        "<meta http-equiv='refresh' content='120'/>\n"
        "</head>\n"
        "<title>"
        );
    client.PRINT_VAR(host_name);
    client.PRINT(
        "</title>\n"
        "<body>\n"
        "<b>"
        );
    client.PRINT_VAR(host_name);
    client.PRINT(
        "</b>\n"
        "<p style = ' background-color: " COLOR_L
        "; padding: 6px'>\n"
        );
}

void MWebserver::print_menu(Print &client)
{
    client.PRINT(
        "<a href='/network.html'><b>Network</b></a>\n"
        "<a href='/system.html'><b>System</b></a>\n"
        "</p>\n"
        );
}

void MWebserver::print_footer(Print &client)
{
    client.PRINT("<hr>\n");
    client.PRINT("MaikOS for Arduino, (C) Maik, GPLv3\n");
    client.PRINT("</body>\n</html>\n");
}

void MWebserver::print_network(Print &client)
{
// DHCP, MDNS, TELNET
    client.PRINT(
        "<script>\n"
        "function dhcp_on() {\n"
        "post('network.html', 'dhcp', 'on');\n"
        "}\n"
        "function dhcp_off() {\n"
        "post('network.html', 'dhcp', 'off');\n"
        "}\n"
        "function mdns_on() {\n"
        "post('network.html', 'mdns', 'on');\n"
        "}\n"
        "function mdns_off() {\n"
        "post('network.html', 'mdns', 'off');\n"
        "}\n"
        "function telnet_on() {\n"
        "post('network.html', 'telnet', 'on');\n"
        "}\n"
        "function telnet_off() {\n"
        "post('network.html', 'telnet', 'off');\n"
        "}\n"
        "</script>\n"
        );
    
    client.PRINT(
        "<b>Network</b>\n"
        "<p>\n<table>\n"
        );
    client.PRINT(
        "<tr>\n"
        "<td>Flags</td>\n"
        "<td>\n");
    if (Flags::get(basic_net.flags, SERVER_FLAG_DHCP_ON)) {
        client.PRINT(
            "<input type='checkbox' id='dhcp' onclick='dhcp_off()' checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' id='dhcp' onclick='dhcp_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='dhcp'>DHCP</label>\n"
        );
    if (Flags::get(basic_net.flags, SERVER_FLAG_MDNS_ON)) {
        client.PRINT(
            "<input type='checkbox' id='mdns' onclick='mdns_off()' checked>\n"
            );
    } else {
        client.PRINT("<input type='checkbox' id='mdns' onclick='mdns_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='mdns'>MDNS</label>\n"
        );
    if (Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON)) {
        client.PRINT(
            "<input type='checkbox' id='telnet' onclick='telnet_off()' checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' id='telnet' onclick='telnet_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='telnet'>Telnet</label>\n"
        "</td>\n</tr>\n"
        );
    
// IP
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='ip'>IP</label></td>\n"
        "<td><input type='text' id='ip' name='ip' value='"
        );
    client.PRINT_VAR(basic_net.ip);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// NETMASK
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='netmask'>Netmask</label></td>\n"
        "<td><input type='text' id='netmask' name='netmask' value='"
        );
    client.PRINT_VAR(basic_net.netmask);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// GATEWAY
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='gateway'>Gateway</label></td>\n"
        "<td><input type='text' id='gateway' name='gateway' value='"
        );
    client.PRINT_VAR(basic_net.gateway);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// DNS
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='dns'>DNS</label></td>\n"
        "<td><input type='text' id='dns' name='dns' value='"
        );
    client.PRINT_VAR(basic_net.dns);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// MAC
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='mac'>MAC</label></td>\n"
        "<td><input type='text' id='mac' name='mac' value='"
        );
    client.PRINT_VAR(basic_net.mac.toString('.'));
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

    client.PRINT(
        "</table>\n</p>\n"
        );
}


void MWebserver::print_clients(Print &client, ClientsNetSettings &clients_net)
{
// NTP, MQTT
    client.PRINT(
        "<script>\n"
        "function ntp_on() {\n"
        "post('network.html', 'ntp', 'on');\n"
        "}\n"
        "function ntp_off() {\n"
        "post('network.html', 'ntp', 'off');\n"
        "}\n"
        "function mqtt_on() {\n"
        "post('network.html', 'mqtt', 'on');\n"
        "}\n"
        "function mqtt_off() {\n"
        "post('network.html', 'mqtt', 'off');\n"
        "}\n"
#ifdef USE_SERVER_URL
        "function ntp_url_on() {\n"
        "post('network.html', 'ntp_url', 'on');\n"
        "}\n"
        "function ntp_url_off() {\n"
        "post('network.html', 'ntp_url', 'off');\n"
        "}\n"
        "function mqtt_url_on() {\n"
        "post('network.html', 'mqtt_url', 'on');\n"
        "}\n"
        "function mqtt_url_off() {\n"
        "post('network.html', 'mqtt_url', 'off');\n"
        "}\n"
#endif
        "</script>\n"
        );

    client.PRINT(
        "<b>Clients</b>\n"
        "<p>\n<table>\n"
        );
    client.PRINT(
        "<tr>\n"
        "<td>Flags</td>\n"
        "<td>\n"
        );
    if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_ON)) {
        client.PRINT(
            "<input type='checkbox' id='ntp' onclick='ntp_off()' checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' id='ntp' onclick='ntp_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='ntp'>NTP</label>\n"
        );

    if (Flags::get(clients_net.flags, CLIENT_FLAG_MQTT_ON)) {
        client.PRINT(
            "<input type='checkbox' id='mqtt' onclick='mqtt_off()' checked>\n"
            );
    } else {
        client.PRINT("<input type='checkbox' id='mqtt' onclick='mqtt_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='mqtt'>MQTT</label>\n"
        );

#ifdef USE_SERVER_URL
    if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_URL)) {
        client.PRINT(
            "<input type='checkbox' id='ntp_url' onclick='ntp_url_off()' checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' id='ntp_url' onclick='ntp_url_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='ntp_url'>NTP_URL</label>\n"
        );

    if (Flags::get(clients_net.flags, CLIENT_FLAG_MQTT_URL)) {
        client.PRINT(
            "<input type='checkbox' id='mqtt_url' onclick='mqtt_url_off()' checked>\n"
            );
    } else {
        client.PRINT("<input type='checkbox' id='mqtt_url' onclick='mqtt_url_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='mqtt_url'>MQTT_URL</label>\n"
        );
#endif
    client.PRINT(
        "</td>\n</tr>\n"
        );
  
// SERVER IP
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='server_ip'>Server IP</label></td>\n"
        "<td><input type='text' id='server_ip' name='server_ip' value='"
        );
    client.PRINT_VAR(clients_net.server_ip);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// NTP_SERVER IP
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='ntp_server_ip'>NTP Server IP</label></td>\n"
        "<td><input type='text' id='ntp_server_ip' name='ntp_server_ip' value='"
        );
    client.PRINT_VAR(clients_net.ntp_server_ip);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// MQTT_SERVER IP
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='mqtt_server_ip'>MQTT Server IP</label></td>\n"
        "<td><input type='text' id='mqtt_server_ip' name='mqtt_server_ip' value='"
        );
    client.PRINT_VAR(clients_net.mqtt_server_ip);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

#ifdef USE_SERVER_URL
// NTP_URL
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='ntp_server_url'>NTP Server URL</label></td>\n"
        "<td><input type='text' id='ntp_server_url' name='ntp_server_url' value='"
        );
    client.PRINT_VAR(clients_net.ntp_server_url);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n");
    
// MQTT_URL
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='mqtt_server_url'>MQTT Server URL</label></td>\n"
        "<td><input type='text' id='mqtt_server_' name='mqtt_server_url' value='");
    client.PRINT_VAR(clients_net.mqtt_server_url);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );
#endif
    
// MQTT_DOMAIN
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='mqtt-domain'>MQTT Domain</label></td>\n"
        "<td><input type='text' id='mqtt-domain' name='mqtt-domain' value='"
        );
    client.PRINT_VAR(clients_net.mqtt_domain);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// MQTT Device Id
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/network.html'>\n"
                 "<td><label for='mqtt-dev-id'>MQTT Device ID</label></td>\n"
                 "<td><input type='number' id='mqtt-dev-id' name='mqtt-dev-id' value='");
    client.PRINT_VAR(clients_net.mqtt_dev_id);
    client.PRINT(
        "'></td>\n</form>\n"
        "</tr>\n"
        );

    client.PRINT(
        "</table>\n</p>\n"
        );
}


void MWebserver::print_system(Print &client, const char *version, const char *board)
{
    client.PRINT(
        "<b>System</b>\n"
        "<p><table>\n"
        );
    client.PRINT(
        "<tr><td>Version</td><td>"
        );
    client.PRINT_VAR(version);
    client.PRINT(
        "</td></tr>\n"
        "<tr><td>Built</td><td>" __DATE__ "</td></tr>\n"
        "<tr><td>Hardware</td><td>"
        );
    client.PRINT_VAR(board);
    client.PRINT(
        "</td></tr>\n"
        "<tr><td>Author</td><td>Maik</td></tr>\n"
        );
}

void MWebserver::print_date(Print &client, const char *date)
{
    client.PRINT(
        "<tr><td>Date</td><td>"
        );
    client.PRINT_VAR(date);
    client.PRINT(
        "</td></tr>\n"
        );
}

void MWebserver::print_time(Print &client, const char *time)
{
    client.PRINT(
        "<tr><td>Time</td><td>"
        );
    client.PRINT_VAR(time);
    client.PRINT(
        "</td></tr>\n"
        );
}

void MWebserver::print_mem_info(Print &client, uint32_t free_stack, uint32_t free_heap)
{
    client.PRINT(
        "<tr><td>Free Stack</td><td>"
        );
    client.PRINT_VAR(free_stack);
    client.PRINT(
        "</td></tr>\n"
        );

    client.PRINT(
        "<tr><td>Free Heap</td><td>"
        );
    client.PRINT_VAR(free_heap);
    client.PRINT(
        "</td></tr>\n"
        );
}

void MWebserver::print_syslog_level(Print &client, int8_t level)
{
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/system.html'>\n"
        "<td><label for='syslog-level'>Syslog Level</label></td>\n"
        "<td><input type='number' id='syslog-level' name='syslog-level' value='"
        );
    client.PRINT_VAR(level);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );
}

void MWebserver::print_save_settings(Print &client)
{
// Script
    client.PRINT(
        "<script>\n"
        "function save() {\n"
        "post('system.html', 'save', 'all');\n"
        "}\n"
        "function set_default() {\n"
        "post('system.html', 'default', 'all');\n"
        "}\n"
        "</script>\n"
        );
// Save Settings
    client.PRINT(
        "<tr>\n<td>Settings</td><td>\n"
        "<button type='button' onclick='save()'>Save</button>\n"
        "<button type='button' onclick='set_default()'>Default</button>\n"
        "</td></tr>\n"
        );
}

void MWebserver::print_reset(Print &client)
{
// Script
    client.PRINT(
        "<script>\n"
        "function reset() {\n"
        "post('system.html', 'system', 'reset');\n"
        "}\n"
        "</script>\n"
        );
// Reset
    client.PRINT(
        "<tr><td>System</td><td>\n"
        "<button type='button' onclick='reset()'>Reset</button>\n"
        "</td></tr>\n"
        );
}

void MWebserver::print_eeprom(Print &client)
{
// Script
    client.PRINT(
        "<script>\n"
        "function EE_clear() {\n"
        "post('system.html', 'eeprom', 'clear');\n"
        "}\n"
        "</script>\n"
        );
// EEPROM clear
    client.PRINT(
        "<tr><td>EEPROM</td><td>\n"
        "<button type='button' onclick='EE_clear()'>Clear</button>\n"
        "</td></tr>\n"
        );
}


void MWebserver::print_system_end(Print &client)
{
    client.PRINT(
        "</table></p>\n"
        );
}


bool MWebserver::handle_network(String &param, String &value)
{
    if (param.compareTo(F("dhcp")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(basic_net.flags, SERVER_FLAG_DHCP_ON);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(basic_net.flags, SERVER_FLAG_DHCP_ON);
        }
    } else if (param.compareTo(F("mdns")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(basic_net.flags, SERVER_FLAG_MDNS_ON);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(basic_net.flags, SERVER_FLAG_MDNS_ON);
        }
    } else if (param.compareTo(F("telnet")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(basic_net.flags, SERVER_FLAG_TELNET_ON);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(basic_net.flags, SERVER_FLAG_TELNET_ON);
        }
    } else if (param.compareTo(F("ip")) == 0) {
        basic_net.ip.fromString(value);
    } else if (param.compareTo(F("netmask")) == 0) {
        basic_net.netmask.fromString(value);
    } else if (param.compareTo(F("gateway")) == 0) {
        basic_net.gateway.fromString(value);
    } else if (param.compareTo(F("dns")) == 0) {
        basic_net.dns.fromString(value);
    } else if (param.compareTo(F("mac")) == 0) {
        basic_net.mac.fromString(value, '.');
    } else {
        return false;
    }
    return true;
}

bool MWebserver::handle_clients(String &param, String &value, ClientsNetSettings &clients_net)
{
    if (param.compareTo(F("ntp")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(clients_net.flags, CLIENT_FLAG_NTP_ON);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(clients_net.flags, CLIENT_FLAG_NTP_ON);
        }
    } else if (param.compareTo(F("ntp_url")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(clients_net.flags, CLIENT_FLAG_NTP_URL);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(clients_net.flags, CLIENT_FLAG_NTP_URL);
        }
    } else if (param.compareTo(F("mqtt")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(clients_net.flags, CLIENT_FLAG_MQTT_ON);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(clients_net.flags, CLIENT_FLAG_MQTT_ON);
        }
    } else if (param.compareTo(F("mqtt_url")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(clients_net.flags, CLIENT_FLAG_MQTT_URL);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(clients_net.flags, CLIENT_FLAG_MQTT_URL);
        }
    } else if (param.compareTo(F("server_ip")) == 0) {
        clients_net.server_ip.fromString(value);
    } else if (param.compareTo(F("ntp_server_ip")) == 0) {
        clients_net.ntp_server_ip.fromString(value);
    } else if (param.compareTo(F("mqtt_server_ip")) == 0) {
        clients_net.mqtt_server_ip.fromString(value);
#ifdef USE_SERVER_URL
    } else if (param.compareTo(F("ntp_server_url")) == 0) {
        clients_net.set_ntp_server(value);
    } else if (param.compareTo(F("mqtt_server_url")) == 0) {
        clients_net.set_mqtt_server(value);
#endif
    } else if (param.compareTo(F("mqtt-domain")) == 0) {
        clients_net.set_mqtt_domain(value);
    } else if (param.compareTo(F("mqtt-dev-id")) == 0) {
        clients_net.mqtt_dev_id = value.toInt();
    } else {
        return false;
    }
    return true;
}
