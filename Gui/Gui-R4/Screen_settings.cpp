//#define DEBUG

#include <Flags.h>
#include <MGui.h>
#include <BasicNetSettings.h>
#include <ClientsNetSettings.h>
#include <IP_Address.h>
#include "Screen_settings.h"
#include "Modules.h"

enum SCREEN_SETTINGS_EVENT{
    EV_B_MENU_PRESSED,
    EV_B_MENU_RELEASED,
    EV_CB_DHCP_CHECKED,
    EV_CB_DHCP_UNCHECKED,
    EV_CB_TELNET_CHECKED,
    EV_CB_TELNET_UNCHECKED,
    EV_CB_NTP_CHECKED,
    EV_CB_NTP_UNCHECKED,
    EV_CB_MQTT_CHECKED,
    EV_CB_MQTT_UNCHECKED,
    EV_B_IP_PRESSED,
    EV_B_IP_RELEASED
};

ScreenSettings::ScreenSettings()
    :
    l_text(4, 4, ORANGE, BG_COLOR, 10, 3), 
    b_menu(180+6, 6, YELLOW, 48, 48, MIcon::draw_menu, this, EV_B_MENU_PRESSED, EV_B_MENU_RELEASED),
    cb_dhcp(4, 60+4, GREEN, GREY, 32, this, EV_CB_DHCP_CHECKED, EV_CB_DHCP_UNCHECKED, 6),
    cb_telnet(4, 100+4, GREEN, GREY, 32, this, EV_CB_TELNET_CHECKED, EV_CB_TELNET_UNCHECKED, 6),
    cb_ntp(4, 140+4, GREEN, GREY, 32, this, EV_CB_NTP_CHECKED, EV_CB_NTP_UNCHECKED, 6),
    cb_mqtt(4, 180+4, GREEN, GREY, 32, this, EV_CB_MQTT_CHECKED, EV_CB_MQTT_UNCHECKED, 6),
    //l_ip(4, 240+4, GREY, BG_COLOR, 4, 2),
    b_ip(4, 220+4, ORANGE, 15, this, EV_B_IP_PRESSED, EV_B_IP_RELEASED)
{
    l_text.set_text(F("Settings"));
    cb_dhcp.set_text(F("DHCP"));
    cb_telnet.set_text(F("Telnet"));
    cb_ntp.set_text(F("NTP"));
    cb_mqtt.set_text(F("MQTT"));
    //l_ip.set_text(F("IP:"));
}

void ScreenSettings::draw()
{
    //MIcon::draw_settings(4, 4, ORANGE, BG_COLOR, 32);
    l_text.draw();
    b_menu.draw();
    cb_dhcp.set(Flags::get(basic_net.flags, SERVER_FLAG_DHCP_ON));
    cb_telnet.set(Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON));
    cb_ntp.set(Flags::get(clients_net.flags, CLIENT_FLAG_NTP_ON));
    cb_mqtt.set(Flags::get(clients_net.flags, CLIENT_FLAG_MQTT_ON));
    //l_ip.draw();
    b_ip.set_text(IP_Address::toString(basic_net.ip));
    b_ip.draw();
}

void ScreenSettings::pressed(int x, int y)
{
    b_menu.pressed(x, y);
    cb_dhcp.pressed(x, y);
    cb_telnet.pressed(x, y);
    cb_ntp.pressed(x, y);
    cb_mqtt.pressed(x, y);
    b_ip.pressed(x, y);
}

void ScreenSettings::released(int x, int y)
{
    b_menu.released(x, y);
    cb_dhcp.released(x, y);
    cb_telnet.released(x, y);
    cb_ntp.released(x, y);
    cb_mqtt.released(x, y);
    b_ip.released(x, y);
}

void ScreenSettings::action(int e)
{
    DEBUGP("Screen Settings Action: ");
    DEBUGP_VAR_LN(e);
    switch(e)
    {
    case EV_B_MENU_PRESSED:
        DEBUGP_LN("B Menu pressed");
        break;
    case EV_B_MENU_RELEASED:
        DEBUGP_LN("B Menu released");
        mgui.set_screen(&screen_menu);
        break;
    case EV_CB_DHCP_CHECKED:
        DEBUGP_LN("CB DHCP checked");
        Flags::set(basic_net.flags, SERVER_FLAG_DHCP_ON);
        break;
    case EV_CB_DHCP_UNCHECKED:
        DEBUGP_LN("CB DHCP unchecked");
        Flags::clear(basic_net.flags, SERVER_FLAG_DHCP_ON);
        break;
    case EV_CB_TELNET_CHECKED:
        DEBUGP_LN("CB Telnet checked");
        Flags::set(basic_net.flags, SERVER_FLAG_TELNET_ON);
        break;
    case EV_CB_TELNET_UNCHECKED:
        DEBUGP_LN("CB Telnet unchecked");
        Flags::clear(basic_net.flags, SERVER_FLAG_TELNET_ON);
        break;
    case EV_CB_NTP_CHECKED:
        DEBUGP_LN("CB NTP checked");
        Flags::set(clients_net.flags, CLIENT_FLAG_NTP_ON);
        break;
    case EV_CB_NTP_UNCHECKED:
        DEBUGP_LN("CB NTP unchecked");
        Flags::clear(clients_net.flags, CLIENT_FLAG_NTP_ON);
        break;
    case EV_CB_MQTT_CHECKED:
        DEBUGP_LN("CB MQTT checked");
        Flags::set(clients_net.flags, CLIENT_FLAG_MQTT_ON);
        break;
    case EV_CB_MQTT_UNCHECKED:
        DEBUGP_LN("CB MQTT unchecked");
        Flags::clear(clients_net.flags, CLIENT_FLAG_MQTT_ON);
        break;
    case EV_B_IP_PRESSED:
        DEBUGP_LN("B IP pressed");
        break;
    case EV_B_IP_RELEASED:
        DEBUGP_LN("B IP released");
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}
