//#define DEBUG

#include <MGui.h>
#include "Screen_sensor.h"
#include "Modules.h"

enum SCREEN_SENSOR_EVENT{
    EV_B_MENU_PRESSED,
    EV_B_MENU_RELEASED
};

ScreenSensor::ScreenSensor()
    :
    MScreen(TASK_INTERVAL_SENSOR),
    l_text(40, 4, RED, BG_COLOR, 10, 3), 
    b_menu(240+8, 8, YELLOW, 64, 64, MIcon::draw_menu, this,
           EV_B_MENU_PRESSED, EV_B_MENU_RELEASED),
    l_inside(4, 80+4, GREY, BG_COLOR, 10, 2),
    l_i_temperature(40+4, 120+4, GREY, BG_COLOR, 12, 2),
    l_i_altitude(40+4, 160+4, GREY, BG_COLOR, 12, 2),
    l_i_humidity(40+4, 200+4, GREY, BG_COLOR, 12, 2),
    l_outside(4, 240+4, GREY, BG_COLOR, 10, 2),
    l_o_temperature(40+4, 280+4, GREY, BG_COLOR, 12, 2),
    l_o_altitude(40+4, 320+4, GREY, BG_COLOR, 12, 2),
    l_o_humidity(40+4, 360+4, GREY, BG_COLOR, 12, 2),
    l_o_light(40+4, 400+4, GREY, BG_COLOR, 12, 2),
    l_o_wind(40+4, 440+4, GREY, BG_COLOR, 15, 2)
{
    l_text.set_text(F("Sensor"));
    l_inside.set_text(F("Inside:"));
    l_outside.set_text(F("Outside:"));
}

void ScreenSensor::draw()
{
    MIcon::draw_sensor(4, 4, RED, BG_COLOR, 32);
    l_text.draw();
    b_menu.draw();
    l_inside.draw();
    l_i_temperature.draw();
    l_i_altitude.draw();
    l_i_humidity.draw();
    l_outside.draw();
    l_o_temperature.draw();
    l_o_altitude.draw();
    l_o_humidity.draw();
    l_o_light.draw();
    l_o_wind.draw();
}

void ScreenSensor::pressed(int x, int y)
{
    b_menu.pressed(x, y);
}

void ScreenSensor::released(int x, int y)
{
    b_menu.released(x, y);
}

void ScreenSensor::action(int e)
{
    DEBUGP("Screen Sensor Action: ");
    DEBUGP_VAR_LN(e);
    switch(e)
    {
    case EV_B_MENU_PRESSED:
        DEBUGP_LN("B Menu pressed");
        break;
    case EV_B_MENU_RELEASED:
        DEBUGP_LN("B Menu released");
        mgui.set_screen(&screen_menu);
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}

void ScreenSensor::set_inside(float temperature, int altitude, int humidity)
{
    l_i_temperature.set_text(String(F("T = ")) + String(temperature) + F(" C"));
    l_i_altitude.set_text(String(F("Alt = ")) + String(altitude) + F(" m"));
    l_i_humidity.set_text(String(F("rH = ")) + String(humidity) + F(" %"));
    mgui.update(&screen_sensor);
    inside_is_set = true;
    }

void ScreenSensor::set_outside(float temperature, int altitude, int humidity, int light, int wind)
{
    l_o_temperature.set_text(String(F("T = ")) + String(temperature) + F(" C"));
    l_o_altitude.set_text(String(F("Alt = ")) + String(altitude) + F(" m"));
    l_o_humidity.set_text(String(F("rH = ")) + String(humidity) + F(" %"));
    l_o_light.set_text(String(F("L = ")) + String(light));
    l_o_wind.set_text(String(F("W = ")) + String(wind) + F(" m/s"));
    mgui.update(&screen_sensor);
    outside_is_set = true;
}

void ScreenSensor::run()
{
    if (inside_is_set == false){
        l_i_temperature.set_text("");
        l_i_altitude.set_text("");
        l_i_humidity.set_text("");
    }
    inside_is_set = false;
    if (outside_is_set == false){
        l_o_temperature.set_text("");
        l_o_altitude.set_text("");
        l_o_humidity.set_text("");
        l_o_light.set_text("");
        l_o_wind.set_text("");
    }
    outside_is_set = false;
    draw();
}

