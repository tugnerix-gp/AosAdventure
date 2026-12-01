#ifndef RUDOLF_WEBSERVER_H_
#define RUDOLF_WEBSERVER_H_

#include "GRB_Strip.h"
#include "PixelStrip.h"
#include "Meter.h"
#include "Matrix.h"

class RudolfWebserver
{
public:
    void print_info(Print &client, const char *mode_name);
    void print_panel(Print &client);
    void print_relay0(Print &client, bool relay0);
    void print_relay1(Print &client, bool relay1);
    void print_panel_end(Print &client);
    void print_grb(Print &client, GRB_Strip &grb_strip1);
    void print_pixel(Print &client, PixelStrip &pixel_strip1);
    void print_meter(Print &client, Meter &meter);
    void print_matrix(Print &client, Matrix &matrix);

    bool handle_grb(String &param, String &value, GRB_Strip &grb_strip1);
    bool handle_pixel(String &param, String &value, PixelStrip &pixel_strip1);
    bool handle_meter(String &param, String &value, Meter &meter);
    bool handle_matrix(String &param, String &value, Matrix &matrix);
};

#endif
