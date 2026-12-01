#define DEBUG


#include "Application.h"
#include "DisplayLV.h"
#include "Screen_home.h"
#include "Screen_menu.h"
#include "Modules.h"
//#include "math.h"

ScreenHome screen_home;

static void event_handler_button_menu(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        screen_menu.draw();
    }
}


void ScreenHome::draw()
{
    if (screen == NULL){
        screen = lv_obj_create(NULL);
        lv_screen_load(screen);

        lv_obj_t *label_title = lv_label_create(screen);
        lv_obj_set_style_text_color(label_title, LV_COLOR_MAKE(0,0xFF,0), LV_STATE_DEFAULT);
        lv_label_set_text(label_title, "HOME");
        lv_obj_set_pos(label_title, 4, 4);
        
        lv_obj_t * button_menu = lv_button_create(screen);
        lv_obj_add_event_cb(button_menu, event_handler_button_menu, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_menu, 200, 4);
        lv_obj_t * button_label = lv_label_create(button_menu);
        lv_label_set_text(button_label, "Menu");
        lv_obj_center(button_label);

        label_date = lv_label_create(screen);
        lv_obj_set_pos(label_date, 4, 80+4);
        label_time = lv_label_create(screen);
        lv_obj_set_pos(label_time, 4, 120+4);
        draw_date_time();
    }
    else {
        lv_screen_load(screen);
        draw_date_time();
    }
}

void ScreenHome::draw_date_time()
{
    char buf[32];
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_WEB, &now);
    lv_label_set_text(label_date, buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_WEB, &now);
    lv_label_set_text(label_time, buf);
}

void ScreenHome::run()
{
    draw_date_time();
}
