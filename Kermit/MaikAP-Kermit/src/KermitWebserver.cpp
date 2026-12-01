
#include <DebugPrint.h>
#include <Flags.h>
#include <MOS_SDCard.h>
#include "KermitWebserver.h"



void KermitWebserver::sensor_to_html(Print & s, const char *name, const char *value, const char *unit)
{
    s.PRINT("<tr>\n<td>");
    s.PRINT_VAR(name);
    s.PRINT("</td>\n<td>");
    s.PRINT_VAR(value);
    s.PRINT("</td>\n<td>");
    s.PRINT_VAR(unit);
    s.PRINT("</td>\n</tr>");
}


void KermitWebserver::print_info(
    Print &client,
    const char *temperature_1,
    const char *pressure,
    const char *altitude,
    const char *temperature_2,
    const char *humidity,
    const char *light_1
    )
{
    client.PRINT_LN("<b>Info</b>\n"
                    "<p><table>\n"
                    "<tr>\n"
                    "<th>Name</th>\n"
                    "<th>Value</th>\n"
                    "<th>Unit</th>\n"
                    "</tr>");

    sensor_to_html(client, "Temperature 1", temperature_1, "*C");
    sensor_to_html(client, "Pressure", pressure, "hPa");
    sensor_to_html(client, "Altitude", altitude, "m");
    sensor_to_html(client, "Temperature 2", temperature_2, "*C");
    sensor_to_html(client, "Humidity", humidity, "%");
    sensor_to_html(client, "Light 1", light_1, "x/1024");
}

void KermitWebserver::print_info_ext(
    Print &client,
    const char *light_2,
    const char *rain,
    const char *wind
    )
{
    sensor_to_html(client, "Light 2", light_2, "x/1024");
    sensor_to_html(client, "Rain", rain, "x/1024");
    sensor_to_html(client, "Wind", wind, "x/1024");
}

void KermitWebserver::print_info_end(Print &client)
{
    client.PRINT_LN("</table></p>");
}

void KermitWebserver::print_panel(Print &client)
{
    client.PRINT(
        "<b>Panel</b><p><table>\n"
        );
}

void KermitWebserver::print_relay0(Print &client, bool relay0)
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

void KermitWebserver::print_relay1(Print &client, bool relay1)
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

void KermitWebserver::print_panel_end(Print &client)
{
    client.PRINT(
        "</table></p>\n"
        );
}

void KermitWebserver::print_application(Print &client, AppSettings &app)
{
    client.PRINT_LN(
        "<script>\n"
        "function display_on() {\n"
        "post('app.html', 'display', 'on');\n"
        "}\n"
        "function display_off() {\n"
        "post('app.html', 'display', 'off');\n"
        "}\n"
        "</script>");

    client.PRINT_LN(
        "<b>Application</b>\n"
        "<p><table>\n"
        "<tr>\n<td>Flags</td>\n<td>\n"
        );
    if (Flags::get(app.flags, APP_FLAG_DISPLAY_ON)) {
        client.PRINT_LN("<input type='checkbox' id='display' onclick='display_off()' checked>\n");
    } else {
        client.PRINT_LN("<input type='checkbox' id='display' onclick='display_on()'>\n");
    }
    client.PRINT_LN("<label for='display'>Display</label></td>\n</tr>\n");

// Altitude
    client.PRINT("<tr>\n"
                 "<form method='POST' action='/app.html'>\n"
                 "<td><label for='altitude'>Altitude</label></td>\n"
                 "<td><input type='number' id='altitude' name='altitude' value='");
    client.PRINT_VAR(app.altitude);
    client.PRINT_LN("'></td>\n</form>\n</tr>");

    client.PRINT_LN("</table></p>");
}


void KermitWebserver::print_graph(Print &client, bool ext)
{
    client.PRINT_LN("<b>Graph</b><p><table>");

// Year
    client.PRINT("<tr><td><form method='POST' action='/graph.html'>\n"
                 "<label for='year'>Year</label></td>\n"
                 "<td><input type='number' id='year' name='year' value='");
    client.PRINT_VAR(graph_year);
    client.PRINT_LN("'></form></td></tr>");
// Month
    client.PRINT("<tr><td><form method='POST' action='/graph.html'>\n"
                 "<label for='month'>Month</label></td>\n"
                 "<td><input type='number' id='month' name='month' value='");
    client.PRINT_VAR(graph_month);
    client.PRINT_LN("'></form></td></tr>");
// Day
    client.PRINT("<tr><td><form method='POST' action='/graph.html'>\n"
                 "<label for='day'>Day</label></td>\n"
                 "<td><input type='number' id='day' name='day' value='");
    client.PRINT_VAR(graph_day);
    client.PRINT_LN("'></form></td></tr></table>");
    

// Graph
    client.PRINT(
        "<script>\n"
        "function temperature1() {\n"
        "post('graph.html', 'graph', 'temperature1');\n"
        "}\n"
        "function pressure() {\n"
        "post('graph.html', 'graph', 'pressure');\n"
        "}\n"
        "function altitude() {\n"
        "post('graph.html', 'graph', 'altitude');\n"
        "}\n"
        "function humidity() {\n"
        "post('graph.html', 'graph', 'humidity');\n"
        "}\n"
        "function temperature2() {\n"
        "post('graph.html', 'graph', 'temperature2');\n"
        "}\n"
        "function light1() {\n"
        "post('graph.html', 'graph', 'light1');\n"
        "}\n"
        );

    if(ext){
        client.PRINT(
            "function light2() {\n"
            "post('graph.html', 'graph', 'light2');\n"
            "}\n"
            "function rain() {\n"
            "post('graph.html', 'graph', 'rain');\n"
            "}\n"
            "function wind() {\n"
            "post('graph.html', 'graph', 'wind');\n"
            "}\n"
            );
    }
    
    client.PRINT(
        "</script>\n"
        );

    client.PRINT("<p><input type='radio' id='graph_t1' onclick='temperature1()'");
    if (graph_sel == TEMPERATURE1) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                 "<label for='graph_t1'>Temperture 1</label>\n"
                 "<input type='radio' id='graph_p' onclick='pressure()'");
    if (graph_sel == PRESSURE) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                 "<label for='graph_p'>Pressure</label>"
                 "<input type='radio' id='graph_alt' onclick='altitude()'");
    if (graph_sel == ALTITUDE) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                 "<label for='graph_alt'>Altitude</label>\n"
                 "<input type='radio' id='graph_hum' onclick='humidity()'");
    if (graph_sel == HUMIDITY) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                 "<label for='graph_hum'>Humidity</label>\n"
                 "<input type='radio' id='graph_t2' onclick='temperature2()'");
    if (graph_sel == TEMPERATURE2) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                 "<label for='graph_t2'>Temperature 2</label>\n"
                 "<br>\n"
                 "<input type='radio' id='graph_light1' onclick='light1()'");
    if (graph_sel == LIGHT1) {
        client.PRINT("checked");
    }
    client.PRINT(">\n"
                 "<label for='graph_light1'>Light 1</label>\n");

    if(ext){
        client.PRINT(
            "<input type='radio' id='graph_light2' onclick='light2()'"
            );
        if (graph_sel == LIGHT2) {
            client.PRINT("checked");
        }
        client.PRINT(">\n"
                     "<label for='graph_light2'>Light 2</label>\n"
                     "<input type='radio' id='graph_rain' onclick='rain()'");
        if (graph_sel == RAIN) {
            client.PRINT("checked");
        }
        client.PRINT(">\n"
                     "<label for='graph_rain'>Rain</label>\n"
                     "<input type='radio' id='graph_wind' onclick='wind()'");
        if (graph_sel == WIND) {
            client.PRINT("checked");
        }
        client.PRINT_LN(">\n"
                        "<label for='graph_wind'>Wind</label></p>");
    }
    client.PRINT_LN("<p>");

    switch(graph_sel)
    {
    case TEMPERATURE1:
        client.PRINT_LN("-30 bis +50 [Grad Celsius]");
        break;
    case PRESSURE:
        client.PRINT_LN("850 bis 1050 [hPa]");
        break;
    case ALTITUDE:
        client.PRINT_LN("-300 bis +300 [m]");
        break;
    case HUMIDITY:
        client.PRINT_LN("0 bis 100 [%]");
        break;
    case TEMPERATURE2:
        client.PRINT_LN("-30 bis +50 [Grad Celsius]");
        break;
    case LIGHT1:
        client.PRINT_LN("0 bis 1024 [x/1024]");
        break;
    case LIGHT2:
        client.PRINT_LN("0 bis 1024 [x/1024]");
        break;
    case RAIN:
        client.PRINT_LN("0 bis 1024 [x/1024]");
        break;
    case WIND:
        client.PRINT_LN("0 bis 1024 [x/1024] 1024 = 32m/s (max 10V = 30m/s)");
        break;
    default:
        break;
    }
    
    // Verbindung wird geschlossen, wir koennen kein file nachladen
    // zeige nur Link zu Image an
    //client.PRINT_LN("</p><p><a href='/img.svg'>IMG</a></p>");

    // Verbindung wird nicht geschlossen, lade Image nach.
    client.PRINT_LN("</p><p><img src='/img.svg'/></p>");
    client.PRINT_LN("<p>0 bis 24 [Stunden] </p>");

    client.PRINT("</table></p>\n");
}


bool KermitWebserver::handle_graph(String &param, String &value, bool ext)
{
    if (param.compareTo(F("graph")) == 0) {
        if (value.compareTo(F("temperature1")) == 0) {
            graph_sel = TEMPERATURE1;
        } else if (value.compareTo(F("pressure")) == 0) {
            graph_sel = PRESSURE;
        } else if (value.compareTo(F("altitude")) == 0) {
            graph_sel = ALTITUDE;
        } else if (value.compareTo(F("humidity")) == 0) {
            graph_sel = HUMIDITY;
        } else if (value.compareTo(F("temperature2")) == 0) {
            graph_sel = TEMPERATURE2;
        } else if (value.compareTo(F("light1")) == 0) {
            graph_sel = LIGHT1;
        } else if (ext){
            if (value.compareTo(F("light2")) == 0) {
                graph_sel = LIGHT2;
            } else if (value.compareTo(F("rain")) == 0) {
                graph_sel = RAIN;
            } else if (value.compareTo(F("wind")) == 0) {
                graph_sel = WIND;
            }
        }
    } else if (param.compareTo(F("year")) == 0) {
        graph_year = value.toInt();
    } else if (param.compareTo(F("month")) == 0) {
        graph_month = value.toInt();
    } else if (param.compareTo(F("day")) == 0) {
        graph_day = value.toInt();
    } else {
        return false;
    }
    return true;
}


bool KermitWebserver::handle_application(String &param, String &value, AppSettings &app)
{
    if (param.compareTo(F("display")) == 0) {
        if (value.compareTo(F("on")) == 0) {
            Flags::set(app.flags, APP_FLAG_DISPLAY_ON);
        }
        else if (value.compareTo(F("off")) == 0) {
            Flags::clear(app.flags, APP_FLAG_DISPLAY_ON);
        }
    } else if (param.compareTo(F("altitude")) == 0) {
        app.altitude = value.toInt();
    } else {
        return false;
    }
    return true;
}
