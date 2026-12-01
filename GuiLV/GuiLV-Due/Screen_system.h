#ifndef SCREEN_SYSTEM_H_
#define SCREEN_SYSTEM_H_


class ScreenSystem
{
private:
    lv_obj_t *screen = NULL;
    lv_obj_t * msg_label = NULL;
public:
    void draw();
    void draw_msg(const char* msg);
};

extern ScreenSystem screen_system;

#endif
