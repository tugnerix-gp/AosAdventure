#ifndef SCREEN_MENU_H_
#define SCREEN_MENU_H_


class ScreenMenu
{
private:
    lv_obj_t *screen = NULL;

public:
    void draw();

};

extern ScreenMenu screen_menu;

#endif
