#ifndef MICON_H_
#define MICON_H_

typedef void (*draw_f_t)(int x, int y, int color, int bg_color, int size);

class MIcon
{
protected:
    int x;
    int y;
    int size_x;
    int size_y;
    int color;
    int bg_color;
    draw_f_t draw_f;

public:


    MIcon(int x, int y, int color, int bg_color, int size_x, int size_y, draw_f_t draw_fd);
    virtual void draw();

    // large icons
    static void draw_off(int x, int y, int color, int bg_color, int size);
    static void draw_time(int x, int y, int color, int bg_color, int size);
    static void draw_menu(int x, int y, int color, int bg_color, int size);
    static void draw_settings(int x, int y, int color, int bg_color, int size);
    static void draw_statistic(int x, int y, int color, int bg_color, int size);
    static void draw_person(int x, int y, int color, int bg_color, int size);
    static void draw_sensor(int x, int y, int color, int bg_color, int size);
    static void draw_computer(int x, int y, int color, int bg_color, int size);
    static void draw_home(int x, int y, int color, int bg_color, int size);
    static void draw_calendar(int x, int y, int color, int bg_color, int size);
    static void draw_game(int x, int y, int color, int bg_color, int size);

    // small icons
    static void draw_play(int x, int y, int color, int bg_color, int size);
    static void draw_stop(int x, int y, int color, int bg_color, int size);
    static void draw_forward(int x, int y, int color, int bg_color, int size);
    static void draw_backward(int x, int y, int color, int bg_color, int size);
    static void draw_ok(int x, int y, int color, int bg_color, int size);
    static void draw_cancel(int x, int y, int color, int bg_color, int size);
    static void draw_checkbox_off(int x, int y, int color, int bg_color, int size);
    static void draw_checkbox_on(int x, int y, int color, int bg_color, int size);
    static void draw_radio_off(int x, int y, int color, int bg_color, int size);
    static void draw_radio_on(int x, int y, int color, int bg_color, int size);
    static void draw_switch_off(int x, int y, int color, int bg_color, int size);
    static void draw_switch_on(int x, int y, int color, int bg_color, int size);
    static void draw_next(int x, int y, int color, int bg_color, int size);
    static void draw_previous(int x, int y, int color, int bg_color, int size);
    static void draw_save(int x, int y, int color, int bg_color, int size);
    static void draw_load(int x, int y, int color, int bg_color, int size);
    static void draw_right(int x, int y, int color, int bg_color, int size);
    static void draw_left(int x, int y, int color, int bg_color, int size);
    static void draw_up(int x, int y, int color, int bg_color, int size);
    static void draw_down(int x, int y, int color, int bg_color, int size);
    static void draw_arrow_right(int x, int y, int color, int bg_color, int size);
    static void draw_arrow_left(int x, int y, int color, int bg_color, int size);
    static void draw_arrow_up(int x, int y, int color, int bg_color, int size);
    static void draw_arrow_down(int x, int y, int color, int bg_color, int size);
    static void draw_minus(int x, int y, int color, int bg_color, int size);
    static void draw_plus(int x, int y, int color, int bg_color, int size);

};

#endif
