#define DEBUG


#include "Application.h"
#include "DisplayLV.h"
#include "Screen_menu.h"
#include "Screen_home.h"
#include "Screen_settings.h"
#include "Screen_system.h"

ScreenMenu screen_menu;

static void event_handler_button_home(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        screen_home.draw();
    }
}

static void event_handler_button_matrix(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = (lv_obj_t*)lv_event_get_target(e);
    if(code == LV_EVENT_CLICKED) {
        uint32_t id = lv_buttonmatrix_get_selected_button(obj);
        DEBUGP_VAR_LN(id);
        switch (id){
        case 0:
            break;
        case 1:
            break;
        case 2:
            screen_settings.draw();
            break;
        case 3:
            screen_system.draw();
            break;
        default:
            break;
        }
    }
}

static const char * button_map[] = {"Menu1", "Menu2", "\n",
                                    "Settings", "System", ""};

void ScreenMenu::draw()
{
    if (screen == NULL){
        screen = lv_obj_create(NULL);
        lv_screen_load(screen);

        lv_obj_t * label_title = lv_label_create(screen);
        lv_obj_set_style_text_color(label_title, LV_COLOR_MAKE(0xFF,0xFF,0), LV_STATE_DEFAULT);
        lv_label_set_text(label_title, "MENU");
        lv_obj_set_pos(label_title, 4, 4);
        
        lv_obj_t * button_home = lv_button_create(screen);
        lv_obj_add_event_cb(button_home, event_handler_button_home, LV_EVENT_ALL, NULL);
        lv_obj_set_pos(button_home, 200, 4);
        lv_obj_t * button_label = lv_label_create(button_home);
        lv_label_set_text(button_label, "Home");
        lv_obj_center(button_label);

        lv_obj_t * button_matrix = lv_buttonmatrix_create(screen);
        lv_buttonmatrix_set_map(button_matrix, button_map);
        lv_obj_align(button_matrix, LV_ALIGN_CENTER, 0, 0);
        lv_obj_add_event_cb(button_matrix, event_handler_button_matrix, LV_EVENT_ALL, NULL);
    }
    else {
        lv_screen_load(screen);
    }
}
