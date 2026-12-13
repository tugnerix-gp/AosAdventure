#include <ArduinoJson.h>
#include <Flags.h>
#include "Modules.h"

void Display::run()
{
    if (!network.link) return;
    if (!Flags::get(settings.app.flags, APP_FLAG_DISPLAY_ON)) return;
    if (!mqttclient.client.connected()) return;
    // Allocate a temporary JsonDocument
    // Don't forget to change the capacity to match your requirements.
    // Use https://arduinojson.org/assistant to compute the capacity.
    StaticJsonDocument<500> doc;
    char buf[200];
    int Alt = hcom.altitude;
    int rH = hcom.sensor.humidity;
    
    // Set the values in the document
    doc[F("T")] = hcom.sensor.temperature_1; 
    doc[F("P")] = hcom.sensor.pressure; 
    doc[F("Alt")] = Alt; 
    doc[F("rH")] = rH; 
    doc[F("L")] = hcom.average_light_1;
    doc[F("R")] = hcom.average_rain;
    doc[F("W")] = hcom.max_wind;

    // Serialize JSON to buf
    if (serializeJson(doc, buf, sizeof(buf))) {
        mqttclient.publish("outside", buf);
    } else {
        MOS_ERROR(E_NUM_SERIALIZE);
    }
}
