#define DEBUG


#include "Application.h"
#include "DisplayLV.h"
#include "Screen_system.h"
#include "Screen_menu.h"
#include "Error.h"
#include "SdCard.h"
#include "Settings.h"
#include "Modules.h"

ScreenSystem screen_system;

static void event_handler_button_menu(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        screen_menu.draw();
    }
}

static void event_handler_button_clear(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        settings.eeprom_clear();
        screen_system.draw_msg("eprom cleared");
    }
}

static void event_handler_button_save(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        settings.write();
        screen_system.draw_msg("settings saved");
    }
}

static void event_handler_button_default(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        settings.set_default();
        screen_system.draw_msg("use default settings");
    }
}

static void event_handler_button_reset(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        error.reset();
    }
}

void ScreenSystem::draw()
{
    if (screen == NULL){
        screen = lv_obj_create(NULL);
        lv_screen_load(screen);

        lv_obj_t *label_title = lv_label_create(screen);
        lv_obj_set_style_text_color(label_title, LV_COLOR_MAKE(0,0xFF,0xFF), 0);
        lv_label_set_text(label_title, "SYSTEM");
        lv_obj_set_pos(label_title, 4, 4);
        
        lv_obj_t * button_menu = lv_button_create(screen);
        lv_obj_add_event_cb(button_menu, event_handler_button_menu, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_menu, 200, 4);
        lv_obj_t * button_label = lv_label_create(button_menu);
        lv_label_set_text(button_label, "Menu");
        lv_obj_center(button_label);


        lv_obj_t * label = lv_label_create(screen);
        lv_label_set_text(label, APP_NAME);
        lv_obj_set_pos(label, 10, 80);

        label = lv_label_create(screen);
        lv_label_set_text(label, VERSION_STR);
        lv_obj_set_pos(label, 160, 80);

        label = lv_label_create(screen);
        lv_label_set_text(label, __DATE__);
        lv_obj_set_pos(label, 10, 120);

        label = lv_label_create(screen);
        lv_label_set_text(label, BOARD_NAME);
        lv_obj_set_pos(label, 10, 160);

        label = lv_label_create(screen);
        lv_label_set_text(label, (String(panel.freeRam()) + " bytes free").c_str());
        lv_obj_set_pos(label, 10, 200);

        label = lv_label_create(screen);
        lv_label_set_text(label, "Loglevel:");
        lv_obj_set_pos(label, 10, 240);

        label = lv_label_create(screen);
        lv_label_set_text(label, "Eprom:");
        lv_obj_set_pos(label, 10, 280);

        lv_obj_t * button_clear = lv_button_create(screen);
        lv_obj_add_event_cb(button_clear, event_handler_button_clear, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_clear, 120, 280);
        button_label = lv_label_create(button_clear);
        lv_label_set_text(button_label, "Clear");
        lv_obj_center(button_label);

        label = lv_label_create(screen);
        lv_label_set_text(label, "Settings:");
        lv_obj_set_pos(label, 10, 320);

        lv_obj_t * button_save = lv_button_create(screen);
        lv_obj_add_event_cb(button_save, event_handler_button_save, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_save, 120, 320);
        button_label = lv_label_create(button_save);
        lv_label_set_text(button_label, "Save");
        lv_obj_center(button_label);

        lv_obj_t * button_default = lv_button_create(screen);
        lv_obj_add_event_cb(button_default, event_handler_button_default, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_default, 220, 320);
        button_label = lv_label_create(button_default);
        lv_label_set_text(button_label, "Defalt");
        lv_obj_center(button_label);

        label = lv_label_create(screen);
        lv_label_set_text(label, "System:");
        lv_obj_set_pos(label, 10, 360);

        lv_obj_t * button_reset = lv_button_create(screen);
        lv_obj_add_event_cb(button_reset, event_handler_button_reset, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_reset, 120, 360);
        button_label = lv_label_create(button_reset);
        lv_label_set_text(button_label, "Reset");
        lv_obj_center(button_label);

        msg_label = lv_label_create(screen);
        lv_label_set_text(msg_label, "");
        lv_obj_align(msg_label, LV_ALIGN_BOTTOM_MID, 0, 0);
    }
    else {
        lv_screen_load(screen);
    }
}

void ScreenSystem::draw_msg(const char* msg)
{
    lv_label_set_text(msg_label, msg);
}
