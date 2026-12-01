
#include <DebugPrint.h>
#include <Flags.h>
#include "RudolfWebserver.h"
#include "MaikAP-Rudolf.h"

void RudolfWebserver::print_info(Print &client, const char *mode_name)
{
    client.PRINT(
        "<b>Info</b>\n"
        "<p><table>\n"
        );

// Mode
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/info.html'>\n"
        "<td><label for='mode'>Mode ID</label></td>\n"
        "<td><input type='number' id='mode' name='mode' value='"
        );
    client.PRINT_VAR(rudolf.app.mode);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// Mode name
    client.PRINT(
        "<tr>\n"
        "<form method='POST' action='/info.html'>\n"
        "<td><label for='modename'>Mode name</label></td>\n"
        "<td><input type='text' id='modename' name='modename' value='"
        );
    client.PRINT_VAR(mode_name);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );

// Mode cycle    
    client.PRINT(
        "<script>\n"
        "function mode_cycle_on() {\n"
        "post('info.html', 'mode_cycle', 'on');\n"
        "}\n"
        "function mode_cycle_off() {\n"
        "post('info.html', 'mode_cycle', 'off');\n"
        "}\n"
        "</script>\n"
        );

    client.PRINT(
        "<tr>\n<td>Mode cycle</td>\n<td>\n"
        );
    if (Flags::get(rudolf.app.flags, APP_FLAG_MODE_CYCLE)) {
        client.PRINT(
            "<input type='checkbox' onclick='mode_cycle_off()' checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' onclick='mode_cycle_on()'>\n"
            );
    }
    client.PRINT(
        "</td></tr>\n"
        );

// Save / Load 
    client.PRINT(
        "<script>\n"
        "function mode_save() {\n"
        "post('info.html', 'mode_save', 'all');\n"
        "}\n"
        "function mode_load() {\n"
        "post('info.html', 'mode_load', 'all');\n"
        "}\n"
        "function mode_default() {\n"
        "post('info.html', 'mode_default', 'all');\n"
        "}\n"
        "</script>\n"
        );

    client.PRINT(
        "<tr><td>Mode</td>\n"
        "<td>"
        "<button type='button' onclick='mode_save()'>Save</button>\n"
        "<button type='button' onclick='mode_load()'>Load</button>\n"
        "<button type='button' onclick='mode_default()'>Default</button>\n"
        "</td></tr>\n"
        );

    client.PRINT(
        "</table></p>\n"
        );
}

void RudolfWebserver::print_panel(Print &client)
{
    client.PRINT(
        "<b>Panel</b><p><table>\n"
        );

// Brightness
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/panel.html'>\n"
                 "<td><label for='brightness'>Brightness</label></td>\n"
                 "<td><input type='number' id='brightness' name='brightness' value='");
    client.PRINT_VAR(rudolf.app.brightness);
    client.PRINT(
        "'></td>\n</form>\n</tr>\n"
        );
}

void RudolfWebserver::print_relay0(Print &client, bool relay0)
{
    client.PRINT(
        "<script>\n"
        "function on0() {\n"
        "post('panel.html', 'relay0', 'on');\n"
        "}\n"
        "function off0() {\n"
        "post('panel.html', 'relay0', 'off');\n"
        "}\n"
        "</script>\n"
        );

    client.PRINT(
        "<tr>\n<td>Relay 0</td>\n<td>\n"
        );
    if (relay0) {
        client.PRINT(
            "<input type='checkbox' onclick='off0()'checked>\n"
            );
    } else {
        client.PRINT(
            "<input type='checkbox' onclick='on0()'>\n"
            );
    }
    client.PRINT(
        "</td></tr>\n"
        );
}

void RudolfWebserver::print_relay1(Print &client, bool relay1)
{
    client.PRINT_LN("<script>\n"
                    "function on1() {\n"
                    "post('panel.html', 'relay1', 'on');\n"
                    "}\n"
                    "function off1() {\n"
                    "post('panel.html', 'relay1', 'off');\n"
                    "}\n"
                    "</script>");

    client.PRINT("<tr>\n<td>Relay 1</td>\n<td>\n");
    if (relay1) {
        client.PRINT( "<input type='checkbox' onclick='off1()'checked>\n");
    } else {
        client.PRINT( "<input type='checkbox' onclick='on1()'>\n");
    }
    client.PRINT_LN("</td></tr>");
}


void RudolfWebserver::print_panel_end(Print &client)
{
    client.PRINT(
        "</table></p>\n"
        );
}


void RudolfWebserver::print_grb(Print &client, GRB_Strip &grb_strip1)
{
    client.PRINT_LN("<b>GRB Strip</b>\n<p><table>");

// Green
    client.PRINT("<tr>\n"
                    "<form method='POST' action='/grb.html'>\n<td>\n"
                    "<label for='green'>GREEN</label>\n"
                    "</td>\n<td>\n"
                    "<input type='number' id='green' name='green' value='");
    client.PRINT_VAR(grb_strip1.green.get());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Red
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/grb.html'>\n<td>\n"
                 "<label for='red'>RED</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='red' name='red' value='");
    client.PRINT_VAR(grb_strip1.red.get());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Blue
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/grb.html'>\n<td>\n"
                 "<label for='blue'>BLUE</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='blue' name='blue' value='");
    client.PRINT_VAR(grb_strip1.blue.get());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");
  
// Fade    
    client.PRINT_LN("<script>\n"
                    "function fade_on() {\n"
                    "post('grb.html', 'fade', 'on');\n"
                    "}\n"
                    "function fade_off() {\n"
                    "post('grb.html', 'fade', 'off');\n"
                    "}\n"
                    "</script>");

    client.PRINT("<tr>\n<td>Fade</td>\n<td>\n");
    if (Flags::get(grb_strip1.flags, GRB_FLAG_FADE)) {
        client.PRINT("<input type='checkbox'  onclick='fade_off()'checked>\n");
    } else {
        client.PRINT("<input type='checkbox'  onclick='fade_on()'>\n");
    }
    client.PRINT_LN("</td></tr>");

// Interval 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/grb.html'>\n<td>\n"
                 "<label for='interval'>Interval</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='interval' name='interval' value='");
    client.PRINT_VAR(grb_strip1.get_interval());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Step 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/grb.html'>\n<td>\n"
                 "<label for='step'>Step</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='step' name='step' value='");
    client.PRINT_VAR(grb_strip1.get_step());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Animation
    client.PRINT_LN("<script>\n"
                    "function anim_off() {\n"
                    "post('grb.html', 'anim', 'off');\n"
                    "}\n"
                    "function anim_random() {\n"
                    "post('grb.html', 'anim', 'random');\n"
                    "}\n"
                    "function anim_cycle() {\n"
                    "post('grb.html', 'anim', 'cycle');\n"
                    "}\n" "function anim_blink() {\n" "post('grb.html', 'anim', 'blink');\n" "}\n" "</script>");

    client.PRINT("<tr>\n<td>Animation</td>\n<td>\n" "<input type='radio' id='anim_off' onclick='anim_off()'");
    if (grb_strip1.anim_get() == GRB_ANIM_OFF) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_off'>OFF</label>\n"
                   "<input type='radio' id='anim_random' onclick='anim_random()'");
    if (grb_strip1.anim_get() == GRB_ANIM_RAND) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_random'>Random</label>"
                   "<input type='radio' id='anim_cycle' onclick='anim_cycle()'");
    if (grb_strip1.anim_get() == GRB_ANIM_CYCLE) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_cycle'>Cycle</label>\n"
                   "<input type='radio' id='anim_blink' onclick='anim_blink()'");
    if (grb_strip1.anim_get() == GRB_ANIM_BLINK) {
        client.PRINT("checked");
    }
    client.PRINT_LN(">\n" "<label for='anim_blink'>Blink</label></td></tr>");



// ON mask 
    client.PRINT_LN("<script>\n"
                   "function on_green_on() {\n"
                   "post('grb.html', 'on_green', 'on');\n"
                   "}\n"
                   "function on_green_off() {\n"
                   "post('grb.html', 'on_green', 'off');\n"
                   "}\n"
                   "function on_red_on() {\n"
                   "post('grb.html', 'on_red', 'on');\n"
                   "}\n"
                   "function on_red_off() {\n"
                   "post('grb.html', 'on_red', 'off');\n"
                   "}\n"
                   "function on_blue_on() {\n"
                   "post('grb.html', 'on_blue', 'on');\n"
                   "}\n"
                   "function on_blue_off() {\n"
                   "post('grb.html', 'on_blue', 'off');\n"
                   "}\n"
                   "</script>");

    client.PRINT_LN("<tr>\n<td>ON Mask</td>\n<td>\n");
    if (Flags::get(grb_strip1.on_mask, COLOR_MASK_GREEN)) {
        client.PRINT_LN("<input type='checkbox' id='on_green' onclick='on_green_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='on_green' onclick='on_green_on()'>\n");
    }
    client.PRINT_LN("<label for='on_green'>Green</label>\n");

    if (Flags::get(grb_strip1.on_mask, COLOR_MASK_RED)) {
        client.PRINT_LN("<input type='checkbox' id='on_red' onclick='on_red_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='on_red' onclick='on_red_on()'>\n");
    }
    client.PRINT_LN("<label for='on_red'>Red</label>\n");

    if (Flags::get(grb_strip1.on_mask, COLOR_MASK_BLUE)) {
        client.PRINT_LN("<input type='checkbox' id='on_blue' onclick='on_blue_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='on_blue' onclick='on_blue_on()'>\n");
    }
    client.PRINT_LN("<label for='on_blue'>Blue</label></td>\n</tr>\n");


// OFF mask 
    client.PRINT_LN("<script>\n"
                   "function off_green_on() {\n"
                   "post('grb.html', 'off_green', 'on');\n"
                   "}\n"
                   "function off_green_off() {\n"
                   "post('grb.html', 'off_green', 'off');\n"
                   "}\n"
                   "function off_red_on() {\n"
                   "post('grb.html', 'off_red', 'on');\n"
                   "}\n"
                   "function off_red_off() {\n"
                   "post('grb.html', 'off_red', 'off');\n"
                   "}\n"
                   "function off_blue_on() {\n"
                   "post('grb.html', 'off_blue', 'on');\n"
                   "}\n"
                   "function off_blue_off() {\n"
                   "post('grb.html', 'off_blue', 'off');\n"
                   "}\n"
                   "</script>");

    client.PRINT_LN("<tr>\n<td>OFF Mask</td>\n<td>\n");
    if (Flags::get(grb_strip1.off_mask, COLOR_MASK_GREEN)) {
        client.PRINT_LN("<input type='checkbox' id='off_green' onclick='off_green_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='off_green' onclick='off_green_on()'>\n");
    }
    client.PRINT_LN("<label for='off_green'>Green</label>\n");

    if (Flags::get(grb_strip1.off_mask, COLOR_MASK_RED)) {
        client.PRINT_LN("<input type='checkbox' id='off_red' onclick='off_red_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='off_red' onclick='off_red_on()'>\n");
    }
    client.PRINT_LN("<label for='off_red'>Red</label>\n");

    if (Flags::get(grb_strip1.off_mask, COLOR_MASK_BLUE)) {
        client.PRINT_LN("<input type='checkbox' id='off_blue' onclick='off_blue_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='off_blue' onclick='off_blue_on()'>\n");
    }
    client.PRINT_LN("<label for='off_blue'>Blue</label></td>\n</tr>\n");

    
// close Table
    client.PRINT_LN("</table></p>");
}



void RudolfWebserver::print_pixel(Print &client, PixelStrip &pixel_strip1)
{
    client.PRINT_LN("<b>Pixel</b>\n<p><table>");

// Green
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/pixel.html'>\n<td>\n"
                 "<label for='green'>GREEN</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='green' name='green' value='");
    client.PRINT_VAR(pixel_strip1.get_green());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Red
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/pixel.html'>\n<td>\n"
                 "<label for='red'>RED</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='red' name='red' value='");
    client.PRINT_VAR(pixel_strip1.get_red());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Blue
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/pixel.html'>\n<td>\n"
                 "<label for='blue'>BLUE</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='blue' name='blue' value='");
    client.PRINT_VAR(pixel_strip1.get_blue());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Interval 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/pixel.html'>\n<td>\n"
                 "<label for='interval'>Interval</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='interval' name='interval' value='");
    client.PRINT_VAR(pixel_strip1.get_interval());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Step 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/pixel.html'>\n<td>\n"
                 "<label for='step'>Step</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='step' name='step' value='");
    client.PRINT_VAR(pixel_strip1.get_step());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Animation
    client.PRINT_LN("<script>\n"
                     "function anim_off() {\n"
                     "post('pixel.html', 'anim', 'off');\n"
                     "}\n"
                     "function anim_random() {\n"
                     "post('pixel.html', 'anim', 'rand');\n"
                     "}\n"
                     "function anim_snow() {\n"
                     "post('pixel.html', 'anim', 'snow');\n"
                     "}\n"
                     "function anim_stars() {\n"
                     "post('pixel.html', 'anim', 'stars');\n"
                     "}\n"
                     "function anim_theater() {\n"
                     "post('pixel.html', 'anim', 'theater');\n"
                     "}\n"
                     "function anim_rainbow() {\n"
                     "post('pixel.html', 'anim', 'rainbow');\n"
                     "}\n"
                     "function anim_theater_rainbow() {\n"
                     "post('pixel.html', 'anim', 'theater_rainbow');\n" "}\n" "</script>");

    client.PRINT("<tr>\n<td>Animation</td>\n<td>\n" "<input type='radio' id='anim_off' onclick='anim_off()'");
    if (pixel_strip1.get_anim() == PIXEL_ANIM_OFF) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_off'>OFF</label>\n"
                   "<input type='radio' id='anim_random' onclick='anim_random()'");
    if (pixel_strip1.get_anim() == PIXEL_ANIM_RAND) {
        client.PRINT("checked");
    }
    client.PRINT_LN(">\n"
                   "<label for='anim_random'>Random</label>"
                   "<input type='radio' id='anim_snow' onclick='anim_snow()'");
    if (pixel_strip1.get_anim() == PIXEL_ANIM_SNOW) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_snow'>Snow</label>\n"
                   "<input type='radio' id='anim_stars' onclick='anim_stars()'");
    if (pixel_strip1.get_anim() == PIXEL_ANIM_STARS) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_stars'>Stars</label>\n"
                   "<input type='radio' id='anim_theater' onclick='anim_theater()'");
    if (pixel_strip1.get_anim() == PIXEL_ANIM_THEATER) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_theater'>Theater</label>\n"
                   "<input type='radio' id='anim_rainbow' onclick='anim_rainbow()'");
    if (pixel_strip1.get_anim() == PIXEL_ANIM_RAINBOW) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                   "<label for='anim_rainbow'>Rainbow</label>\n"
                   "<input type='radio' id='anim_theater_rainbow' onclick='anim_theater_rainbow()'");
    if (pixel_strip1.get_anim() == PIXEL_ANIM_THEATER_RAINBOW) {
        client.PRINT("checked");
    }
    client.PRINT_LN(">\n" "<label for='anim_theater_rainbow'>TheaterRainbow</label></td></tr>");




// Blink on mask 
    client.PRINT_LN("<script>\n"
                   "function on_green_on() {\n"
                   "post('pixel.html', 'on_green', 'on');\n"
                   "}\n"
                   "function on_green_off() {\n"
                   "post('pixel.html', 'on_green', 'off');\n"
                   "}\n"
                   "function on_red_on() {\n"
                   "post('pixel.html', 'on_red', 'on');\n"
                   "}\n"
                   "function on_red_off() {\n"
                   "post('pixel.html', 'on_red', 'off');\n"
                   "}\n"
                   "function on_blue_on() {\n"
                   "post('pixel.html', 'on_blue', 'on');\n"
                   "}\n"
                   "function on_blue_off() {\n"
                   "post('pixel.html', 'on_blue', 'off');\n"
                   "}\n"
                   "</script>");

    client.PRINT_LN("<tr>\n<td>ON Mask</td>\n<td>\n");
    if (Flags::get(pixel_strip1.on_mask, COLOR_MASK_GREEN)) {
        client.PRINT_LN("<input type='checkbox' id='on_green' onclick='on_green_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='on_green' onclick='on_green_on()'>\n");
    }
    client.PRINT_LN("<label for='on_green'>Green</label>\n");

    if (Flags::get(pixel_strip1.on_mask, COLOR_MASK_RED)) {
        client.PRINT_LN("<input type='checkbox' id='on_red' onclick='on_red_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='on_red' onclick='on_red_on()'>\n");
    }
    client.PRINT_LN("<label for='on_red'>Red</label>\n");

    if (Flags::get(pixel_strip1.on_mask, COLOR_MASK_BLUE)) {
        client.PRINT_LN("<input type='checkbox' id='on_blue' onclick='on_blue_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='on_blue' onclick='on_blue_on()'>\n");
    }
    client.PRINT_LN("<label for='on_blue'>Blue</label></td>\n</tr>\n");




// Blink off mask 
    client.PRINT_LN("<script>\n"
                   "function off_green_on() {\n"
                   "post('pixel.html', 'off_green', 'on');\n"
                   "}\n"
                   "function off_green_off() {\n"
                   "post('pixel.html', 'off_green', 'off');\n"
                   "}\n"
                   "function off_red_on() {\n"
                   "post('pixel.html', 'off_red', 'on');\n"
                   "}\n"
                   "function off_red_off() {\n"
                   "post('pixel.html', 'off_red', 'off');\n"
                   "}\n"
                   "function off_blue_on() {\n"
                   "post('pixel.html', 'off_blue', 'on');\n"
                   "}\n"
                   "function off_blue_off() {\n"
                   "post('pixel.html', 'off_blue', 'off');\n"
                   "}\n"
                   "</script>");

    client.PRINT_LN("<tr>\n<td>OFF Mask</td>\n<td>\n");
    if (Flags::get(pixel_strip1.off_mask, COLOR_MASK_GREEN)) {
        client.PRINT_LN("<input type='checkbox' id='off_green' onclick='off_green_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='off_green' onclick='off_green_on()'>\n");
    }
    client.PRINT_LN("<label for='off_green'>Green</label>\n");

    if (Flags::get(pixel_strip1.off_mask, COLOR_MASK_RED)) {
        client.PRINT_LN("<input type='checkbox' id='off_red' onclick='off_red_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='off_red' onclick='off_red_on()'>\n");
    }
    client.PRINT_LN("<label for='off_red'>Red</label>\n");

    if (Flags::get(pixel_strip1.off_mask, COLOR_MASK_BLUE)) {
        client.PRINT_LN("<input type='checkbox' id='off_blue' onclick='off_blue_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='off_blue' onclick='off_blue_on()'>\n");
    }
    client.PRINT_LN("<label for='off_blue'>Blue</label></td>\n</tr>\n");
// close Table
    client.PRINT_LN("</table></p>");

}

void RudolfWebserver::print_meter(Print &client, Meter &meter)
{    
    client.PRINT_LN("<b>Meter</b>\n<p><table>");
// Meter Prozent
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/pixel.html'>\n<td>\n"
                 "<label for='prozent'>Prozent</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='prozent' name='prozent' value='");
    client.PRINT_VAR(meter.value);
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Meter Temperatur
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/pixel.html'>\n<td>\n"
                 "<label for='temperatur'>Temperatur</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='temperatur' name='temperatur' value='");
    client.PRINT_VAR(meter.value);
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// close Table
    client.PRINT_LN("</table></p>");
}



void RudolfWebserver::print_matrix(Print &client, Matrix &matrix)
{
    client.PRINT_LN("<b>Matrix</b>\n<p><table>");

// Green
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='green'>GREEN</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='green' name='green' value='");
    client.PRINT_VAR(matrix.get_green());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Red
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='red'>RED</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='red' name='red' value='");
    client.PRINT_VAR(matrix.get_red());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Blue
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='blue'>BLUE</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='blue' name='blue' value='");
    client.PRINT_VAR(matrix.get_blue());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// BG_Green
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='bg_green'>BG GREEN</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='bg_green' name='bg_green' value='");
    client.PRINT_VAR(matrix.get_bg_green());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// BG Red
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='bg_red'>BG RED</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='bg_red' name='bg_red' value='");
    client.PRINT_VAR(matrix.get_bg_red());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// BG Blue
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='bg_blue'>BG_BLUE</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='bg_blue' name='bg_blue' value='");
    client.PRINT_VAR(matrix.get_bg_blue());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Interval 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='interval'>Interval</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='interval' name='interval' value='");
    client.PRINT_VAR(matrix.get_interval());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Message 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='msg'>Message</label>\n"
                 "</td>\n<td>\n"
                 "<input type='text' id='msg' name='msg' value='");
    client.PRINT_VAR(matrix.get_msg());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Message ID 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='msgid'>Msg ID</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='msgid' name='msgid' value='");
    client.PRINT_VAR(matrix.get_msg_id());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Big emoji 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='bigemoji'>Big emoji</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='bigemoji' name='bigemoji' value='");
    client.PRINT_VAR(matrix.get_big_emoji_id());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// Small emoji 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='smallemoji'>Small emoji</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='smallemoji' name='smallemoji' value='");
    client.PRINT_VAR(matrix.get_small_emoji_id());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");

// One Color emoji 
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/matrix.html'>\n<td>\n"
                 "<label for='oneemoji'>One color emoji</label>\n"
                 "</td>\n<td>\n"
                 "<input type='number' id='oneemoji' name='oneemoji' value='");
    client.PRINT_VAR(matrix.get_one_color_emoji_id());
    client.PRINT_LN("'>\n</td>\n</form>\n</tr>");


// close Table
    client.PRINT_LN("</table></p>");
}


bool RudolfWebserver::handle_grb(String &param, String &value, GRB_Strip &grb_strip1)
{
    if (param.compareTo(F("green")) == 0) {
        grb_strip1.green.set(value.toInt());
    } else if (param.compareTo(F("red")) == 0) {
        grb_strip1.red.set(value.toInt());
    } else if (param.compareTo(F("blue")) == 0) {
        grb_strip1.blue.set(value.toInt());
    } else if (param.compareTo(F("fade")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(grb_strip1.flags, GRB_FLAG_FADE);
        } else if (value.compareTo(F("off")) == 0) {
            Flags::clear(grb_strip1.flags, GRB_FLAG_FADE);
        }
    } else if (param.compareTo(F("interval")) == 0) {
        grb_strip1.set_interval(value.toInt());
    } else if (param.compareTo(F("step")) == 0) {
        grb_strip1.set_step(value.toInt());
    } else if (param.compareTo(F("anim")) == 0) {
        if (value.compareTo(F("blink")) == 0) {
            grb_strip1.anim_color_blink_on();
        } else if (value.compareTo(F("cycle")) == 0) {
            grb_strip1.anim_color_cycle_on();
        } else if (value.compareTo(F("random")) == 0) {
            grb_strip1.anim_color_rand_on();
        } else if (value.compareTo(F("off")) == 0) {
            grb_strip1.anim_off();
        }
    } else if (param.compareTo(F("on_green")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(grb_strip1.on_mask, COLOR_MASK_GREEN);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(grb_strip1.on_mask, COLOR_MASK_GREEN);
        }
    } else if (param.compareTo(F("on_red")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(grb_strip1.on_mask, COLOR_MASK_RED);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(grb_strip1.on_mask, COLOR_MASK_RED);
        }
    } else if (param.compareTo(F("on_blue")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(grb_strip1.on_mask, COLOR_MASK_BLUE);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(grb_strip1.on_mask, COLOR_MASK_BLUE);
        }
    } else if (param.compareTo(F("off_green")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(grb_strip1.off_mask, COLOR_MASK_GREEN);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(grb_strip1.off_mask, COLOR_MASK_GREEN);
        }
    } else if (param.compareTo(F("off_red")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(grb_strip1.off_mask, COLOR_MASK_RED);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(grb_strip1.off_mask, COLOR_MASK_RED);
        }
    } else if (param.compareTo(F("off_blue")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(grb_strip1.off_mask, COLOR_MASK_BLUE);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(grb_strip1.off_mask, COLOR_MASK_BLUE);
        }
    } else {
        return false;
    }
    return true;
}


bool RudolfWebserver::handle_pixel(String &param, String &value, PixelStrip &pixel_strip1)
{
    if (param.compareTo(F("green")) == 0) {
        pixel_strip1.set_green(value.toInt());
    } else if (param.compareTo(F("red")) == 0) {
        pixel_strip1.set_red(value.toInt());
    } else if (param.compareTo(F("blue")) == 0) {
        pixel_strip1.set_blue(value.toInt());
    } else if (param.compareTo(F("interval")) == 0) {
        pixel_strip1.set_interval(value.toInt());
    } else if (param.compareTo(F("step")) == 0) {
        pixel_strip1.set_step(value.toInt());
    } else if (param.compareTo(F("anim")) == 0) {
        if (value.compareTo(F("off")) == 0) {
            pixel_strip1.set_anim(PIXEL_ANIM_OFF);
        } else if (value.compareTo(F("rand")) == 0) {
            pixel_strip1.set_anim(PIXEL_ANIM_RAND);
        } else if (value.compareTo(F("snow")) == 0) {
            pixel_strip1.set_anim(PIXEL_ANIM_SNOW);
        } else if (value.compareTo(F("stars")) == 0) {
            pixel_strip1.set_anim(PIXEL_ANIM_STARS);
        } else if (value.compareTo(F("theater")) == 0) {
            pixel_strip1.set_anim(PIXEL_ANIM_THEATER);
        } else if (value.compareTo(F("rainbow")) == 0) {
            pixel_strip1.set_anim(PIXEL_ANIM_RAINBOW);
        } else if (value.compareTo(F("theater_rainbow")) == 0) {
            pixel_strip1.set_anim(PIXEL_ANIM_THEATER_RAINBOW);
        }
    } else if (param.compareTo(F("on_green")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(pixel_strip1.on_mask, COLOR_MASK_GREEN);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(pixel_strip1.on_mask, COLOR_MASK_GREEN);
        }
    } else if (param.compareTo(F("on_red")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(pixel_strip1.on_mask, COLOR_MASK_RED);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(pixel_strip1.on_mask, COLOR_MASK_RED);
        }
    } else if (param.compareTo(F("on_blue")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(pixel_strip1.on_mask, COLOR_MASK_BLUE);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(pixel_strip1.on_mask, COLOR_MASK_BLUE);
        }
    } else if (param.compareTo(F("off_green")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(pixel_strip1.off_mask, COLOR_MASK_GREEN);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(pixel_strip1.off_mask, COLOR_MASK_GREEN);
        }
    } else if (param.compareTo(F("off_red")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(pixel_strip1.off_mask, COLOR_MASK_RED);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(pixel_strip1.off_mask, COLOR_MASK_RED);
        }
    } else if (param.compareTo(F("off_blue")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(pixel_strip1.off_mask, COLOR_MASK_BLUE);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(pixel_strip1.off_mask, COLOR_MASK_BLUE);
        }
    } else {
        return false;
    }
    return true;
}


bool RudolfWebserver::handle_meter(String &param, String &value, Meter &meter)
{
    if (param.compareTo(F("prozent")) == 0) {
        meter.prozent(value.toInt());
    } else if (param.compareTo(F("temperatur")) == 0) {
        meter.temperatur(value.toInt());
    } else {
        return false;
    }
    return true;
}


bool RudolfWebserver::handle_matrix(String &param, String &value, Matrix &matrix)
{
    if (param.compareTo(F("green")) == 0) {
        matrix.set_green(value.toInt());
    } else if (param.compareTo(F("red")) == 0) {
        matrix.set_red(value.toInt());
    } else if (param.compareTo(F("blue")) == 0) {
        matrix.set_blue(value.toInt());
    } else if (param.compareTo(F("bg_green")) == 0) {
        matrix.set_bg_green(value.toInt());
    } else if (param.compareTo(F("bg_red")) == 0) {
        matrix.set_bg_red(value.toInt());
    } else if (param.compareTo(F("bg_blue")) == 0) {
        matrix.set_bg_blue(value.toInt());
    } else if (param.compareTo(F("interval")) == 0) {
        matrix.set_interval(value.toInt());
    } else if (param.compareTo(F("msg")) == 0) {
        matrix.set_msg(value);
    } else if (param.compareTo(F("msgid")) == 0) {
        matrix.set_msg_id(value.toInt());
    } else if (param.compareTo(F("bigemoji")) == 0) {
        matrix.set_big_emoji_id(value.toInt());
    } else if (param.compareTo(F("smallemoji")) == 0) {
        matrix.set_small_emoji_id(value.toInt());
    } else if (param.compareTo(F("oneemoji")) == 0) {
        matrix.set_one_color_emoji_id(value.toInt());
    } else {
        return false;
    }
    return true;
}
