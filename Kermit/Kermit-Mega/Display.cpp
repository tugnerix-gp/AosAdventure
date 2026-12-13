#include <ArduinoJson.h>
#include <Flags.h>
#include "Moduls.h"

void Display::run()
{
    if (!network.link) return;
    if (!Flags::get(settings.app.flags, APP_FLAG_DISPLAY_ON)) return;
    if (!mqttclient.client.connected()) return;
    // Allocate a temporary JsonDocument
    // Don't forget to change the capacity to match your requirements.
    // Use https://arduinojson.org/assistant to compute the capacity.
    StaticJsonDocument<800> doc;
    char buf[300];
    int Alt = barometer.get_altitude();
    int rH = humidity.get_humidity();
    
    // Set the values in the document
    doc[F("T")] = barometer.get_temperature(); 
    doc[F("P")] = barometer.get_pressure_hPa(); 
    doc[F("Alt")] = Alt; 
    doc[F("rH")] = rH; 
    doc[F("L")] = analogRead(LIGHT_SENSOR_1);
    // Serialize JSON to buf
    if (serializeJson(doc, buf, sizeof(buf))) {
        mqttclient.publish("inside", buf);
    } else {
        MOS_ERROR(E_NUM_SERIALIZE);
    }
}
