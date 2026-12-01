#define DEBUG


#include <BasicNetSettings.h>
#include <ClientsNetSettings.h>
#include <IP_Address.h>
#include <Flags.h>
#include "Application.h"
#include "DisplayLV.h"
#include "Screen_settings.h"
#include "Screen_menu.h"

ScreenSettings screen_settings;

static void event_handler_button_menu(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        screen_menu.draw();
    }
}

static void event_handler_checkbox_dhcp(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = (lv_obj_t*)lv_event_get_target(e);
    if(code == LV_EVENT_VALUE_CHANGED) {
        bool state = lv_obj_get_state(obj) & LV_STATE_CHECKED;
        if (state)
            Flags::set(basic_net.flags, SERVER_FLAG_DHCP_ON);
        else
            Flags::clear(basic_net.flags, SERVER_FLAG_DHCP_ON);
    }
}

static void event_handler_checkbox_telnet(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = (lv_obj_t*)lv_event_get_target(e);
    if(code == LV_EVENT_VALUE_CHANGED) {
        bool state = lv_obj_get_state(obj) & LV_STATE_CHECKED;;
        if (state)
            Flags::set(basic_net.flags, SERVER_FLAG_TELNET_ON);
        else
            Flags::clear(basic_net.flags, SERVER_FLAG_TELNET_ON);
    }
}

static void event_handler_checkbox_ntp(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = (lv_obj_t*)lv_event_get_target(e);
    if(code == LV_EVENT_VALUE_CHANGED) {
        bool state = lv_obj_get_state(obj) & LV_STATE_CHECKED;;
        if (state)
            Flags::set(clients_net.flags, CLIENT_FLAG_NTP_ON);
        else
            Flags::clear(clients_net.flags, CLIENT_FLAG_NTP_ON);
    }
}

static void event_handler_checkbox_mqtt(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = (lv_obj_t*)lv_event_get_target(e);
    if(code == LV_EVENT_VALUE_CHANGED) {
        bool state = lv_obj_get_state(obj) & LV_STATE_CHECKED;;
        if (state)
            Flags::set(clients_net.flags, CLIENT_FLAG_MQTT_ON);
        else
            Flags::clear(clients_net.flags, CLIENT_FLAG_MQTT_ON);
    }
}

void ScreenSettings::draw()
{
    if (screen == NULL){
        screen = lv_obj_create(NULL);
        lv_screen_load(screen);

        lv_obj_t *label_title = lv_label_create(screen);
        lv_obj_set_style_text_color(label_title, LV_COLOR_MAKE(0xFF,0xFF,0), LV_STATE_DEFAULT);
        lv_label_set_text(label_title, "SETTINGS");
        lv_obj_set_pos(label_title, 4, 4);
        
        lv_obj_t * button_menu = lv_button_create(screen);
        lv_obj_add_event_cb(button_menu, event_handler_button_menu, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_menu, 200, 4);
        lv_obj_t * button_label = lv_label_create(button_menu);
        lv_label_set_text(button_label, "Menu");
        lv_obj_center(button_label);

        lv_obj_t * cb = lv_checkbox_create(screen);
        lv_obj_set_pos(cb, 10, 80);
        lv_checkbox_set_text(cb, "DHCP");
        if (Flags::get(basic_net.flags, SERVER_FLAG_DHCP_ON)){
            lv_obj_add_state(cb, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(cb, event_handler_checkbox_dhcp, LV_EVENT_ALL, NULL);
        
        cb = lv_checkbox_create(screen);
        lv_obj_set_pos(cb, 10, 120);
        lv_checkbox_set_text(cb, "Telnet");
        if (Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON)){
            lv_obj_add_state(cb, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(cb, event_handler_checkbox_telnet, LV_EVENT_ALL, NULL);
        
        cb = lv_checkbox_create(screen);
        lv_obj_set_pos(cb, 10, 160);
        lv_checkbox_set_text(cb, "NTP");
        if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_ON)){
            lv_obj_add_state(cb, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(cb, event_handler_checkbox_ntp, LV_EVENT_ALL, NULL);
        
        cb = lv_checkbox_create(screen);
        lv_obj_set_pos(cb, 10, 200);
        lv_checkbox_set_text(cb, "MQTT");
        if (Flags::get(clients_net.flags, CLIENT_FLAG_MQTT_ON)){
            lv_obj_add_state(cb, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(cb, event_handler_checkbox_mqtt, LV_EVENT_ALL, NULL);


        lv_obj_t * ip_label = lv_label_create(screen);
        lv_label_set_text(ip_label, "IP:");
        lv_obj_set_pos(ip_label, 10, 240);

        lv_obj_t * ip_text = lv_label_create(screen);
        lv_label_set_text(ip_text, IP_Address::toString(basic_net.ip).c_str());
        lv_obj_set_pos(ip_text, 80, 240);
    }
    else {
        lv_screen_load(screen);
    }
}
