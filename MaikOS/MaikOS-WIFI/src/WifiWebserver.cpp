
#include <Flags.h>
#include <WifiInfoHandler.h>
#include <WifiNetSettings.h>
#include "WifiWebserver.h"

void WifiWebserver::print_wifi(Print &client)
{
// WIFI FLAGS
    client.PRINT(
        "<script>\n"
        "function timed_off_on() {\n"
        "post('network.html', 'timed_off', 'on');\n"
        "}\n"
        "function timed_off_off() {\n"
        "post('network.html', 'timed_off', 'off');\n"
        "}\n"
        "function wifi_scan() {\n"
        "post('network.html', 'wifi', 'scan');\n"
        "}\n"
        "</script>\n"
        );

    client.PRINT(
        "<b>WiFi</b>\n"
        "<p>\n<table>\n"
        );
    client.PRINT(
        "<tr>\n<td>Flags</td>\n<td>\n"
        );
    if (Flags::get(wifi_net.flags, WIFI_FLAG_TIMED_OFF_ON)) {
        client.PRINT(
            "<input type='checkbox' id='timed_off' onclick='timed_off_off()' checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' id='timed_off' onclick='timed_off_on()'>\n"
            );
    }
    client.PRINT(
        "<label for='timed_off'>Timed OFF</label>\n"
        "</td>\n</tr>\n"
        );
    
// Hour OFF
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='hour_off'>Hour OFF</label></td>\n"
        "<td><input type='number' id='hour_off' name='hour_off' value='"
        );
    client.PRINT_VAR(wifi_net.hour_off);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// Minute OFF
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='minute_off'>Minute OFF</label></td>\n"
        "<td><input type='number' id='minute_off' name='minute_off' value='"
        );
    client.PRINT_VAR(wifi_net.minute_off);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// Hour ON
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='hour_on'>Hour ON</label></td>\n"
        "<td><input type='number' id='hour_on' name='hour_on' value='"
        );
    client.PRINT_VAR(wifi_net.hour_on);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// Minute ON
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/network.html'>\n"
        "<td><label for='minute_on'>Minute ON</label></td>\n"
        "<td><input type='number' id='minute_on' name='minute_on' value='"
        );
    client.PRINT_VAR(wifi_net.minute_on);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );
// Wifi Info
    client.PRINT(
        "<tr><td>WiFi SSID</td><td>"
        );
    client.PRINT_VAR(wifi_net.ssid);
    client.PRINT(
        "</td></tr>\n"
        "<tr><td>WiFi</td><td>\n"
        );
    client.PRINT(
        "<button type='button' onclick='wifi_scan()'>Scan</button>\n"
        "</td></tr>\n"
        );
    client.PRINT(
        "</table>\n</p>\n"
        );
}


void WifiWebserver::print_wifi_scan(Print &client)
{
    client.PRINT(
        "<b>WiFi Scan:</b>\n"
        "<plaintext>"
        );
    if (wifiinfohandler) wifiinfohandler->scan(client);
}


bool WifiWebserver::handle_wifi(String &param, String &value)
{
    if (param.compareTo(F("timed_off")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(wifi_net.flags, WIFI_FLAG_TIMED_OFF_ON);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(wifi_net.flags, WIFI_FLAG_TIMED_OFF_ON);
        }
    } else if (param.compareTo(F("hour_off")) == 0) {
        wifi_net.hour_off = value.toInt();
    } else if (param.compareTo(F("minute_off")) == 0) {
        wifi_net.minute_off = value.toInt();
    } else if (param.compareTo(F("hour_on")) == 0) {
        wifi_net.hour_on = value.toInt();
    } else if (param.compareTo(F("minute_on")) == 0) {
        wifi_net.minute_on = value.toInt();
    } else {
        return false;
    }
    return true;
}
