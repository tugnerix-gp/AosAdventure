#ifndef SCREEN_SETTINGS_H_
#define SCREEN_SETTINGS_H_


class ScreenSettings
{
private:
    lv_obj_t *screen = NULL;

public:
    void draw();

};

extern ScreenSettings screen_settings;

#endif
