#ifndef SCREEN_SENSOR_H_
#define SCREEN_SENSOR_H_

#include <MButtonIcon.h>
#include <MScreen.h>
#include <MLabel.h>

#define TASK_INTERVAL_SENSOR (10 * 60 * 1000L) // 10 min

class ScreenSensor : public MScreen
{
private:
    bool inside_is_set = false;
    bool outside_is_set = false;
    
    MLabel l_text;
    MButtonIcon b_menu;
    MLabel l_inside;
    MLabel l_i_temperature;
    MLabel l_i_altitude;
    MLabel l_i_humidity;
    MLabel l_outside;
    MLabel l_o_temperature;
    MLabel l_o_altitude;
    MLabel l_o_humidity;
    MLabel l_o_light;
    MLabel l_o_wind;

public:
    ScreenSensor();
    void run();
    void draw();
    void pressed(int x, int y);
    void released(int x, int y);
    void action(int e);
    void set_inside(float temperature, int altitude, int humidity);
    void set_outside(float temperature, int altitude, int humidity, int light, int wind);
};



#endif
