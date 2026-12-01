#ifndef SCREEN_HOME_H_
#define SCREEN_HOME_H_

#include <lvgl.h>
#include <Task.h>


#define TASK_INTERVAL_SCREEN_HOME (1000L)


class ScreenHome : public Task
{
private:
    lv_obj_t *screen = NULL;
    lv_obj_t *label_date;
    lv_obj_t *label_time;
    
public:
    ScreenHome():Task(TASK_INTERVAL_DISPLAY){};
    void draw();
    void draw_date_time();
    void run();
};

extern ScreenHome screen_home;

#endif
