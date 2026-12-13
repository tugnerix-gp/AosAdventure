
#define DEBUG

#include <ClientsNetSettings.h>
#include <DebugPrint.h>
#include "MqttClient.h"
#include "Modules.h"

MqttClient mqttclient;

MqttClient::MqttClient()
    :
    MQTT_Service(wifiClient)
{
}

void MqttClient::subscribe()
{
    String topic;
    DEBUGP_LN("MQTT subscribe");
    topic = String(clients_net.mqtt_domain) + F("/" APP_NAME_KERMIT "/+/inside");
    client.subscribe(topic.c_str());
    topic = String(clients_net.mqtt_domain) + F("/" APP_NAME_KERMIT "/+/outside");
    client.subscribe(topic.c_str());
}

void MqttClient::control(byte * payload, unsigned int length)
{
    // Allocate the JSON document
    //
    // Inside the brackets, 200 is the capacity of the memory pool in bytes.
    // Don't forget to change this value to match your JSON document.
    // Use https://arduinojson.org/v6/assistant to compute the capacity.
    StaticJsonDocument < 500 > doc;

    // StaticJsonDocument<N> allocates memory on the stack, it can be
    // replaced by DynamicJsonDocument which allocates in the heap.
    //
    // DynamicJsonDocument doc(200);

    // JSON input string.
    //
    // Using a char[], as shown here, enables the "zero-copy" mode. This mode uses
    // the minimal amount of memory because the JsonDocument stores pointers to
    // the input buffer.
    // If you use another type of input, ArduinoJson must copy the strings from
    // the input to the JsonDocument, so you need to increase the capacity of the
    // JsonDocument.

    DEBUGP_LN("MQTT-> control");

    // Deserialize the JSON document
    DeserializationError error = deserializeJson(doc, payload);

    // Test if parsing succeeds.
    if (error) {
        MOS_ERROR(E_NUM_DESERIALIZE);
        DEBUGP_VAR_LN(error.f_str());
        return;
    }

    JsonObject root = doc.as<JsonObject>(); // here you have to use doc.as!!!

    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    const char *func = root[F("func")];

    if (strcmp("set", func) == 0) {
        uint8_t idx = root[F("idx")];
        DEBUGP("set:");
        DEBUGP_VAR_LN(idx);
        relay.set(idx);
    } else if (strcmp("clear", func) == 0) {
        uint8_t idx = root[F("idx")];
        DEBUGP("clear:");
        DEBUGP_VAR_LN(idx);
        relay.clear(idx);
    }
}

void MqttClient::message(char* app, int device_id, char* msg, byte* payload, unsigned int length)
{
    DEBUGP("MQTT Message: ");
    DEBUGP_VAR(app);
    DEBUGP(":");
    DEBUGP_VAR(device_id);
    DEBUGP(",");
    DEBUGP_VAR_LN(msg);
    if (strcmp(APP_NAME_KERMIT, app) == 0) {
        // Wetter Daten empfangen
        if (strcmp("inside", msg) == 0) {
            parse_inside(payload, length);
        }
        else if (strcmp("outside", msg) == 0) {
            parse_outside(payload, length);
        }
    }
}

void MqttClient::parse_inside(byte *payload, unsigned int length)
{
    // Allocate the JSON document
    //
    // Inside the brackets, 200 is the capacity of the memory pool in bytes.
    // Don't forget to change this value to match your JSON document.
    // Use https://arduinojson.org/v6/assistant to compute the capacity.
    StaticJsonDocument < 500 > doc;

    // StaticJsonDocument<N> allocates memory on the stack, it can be
    // replaced by DynamicJsonDocument which allocates in the heap.
    //
    // DynamicJsonDocument doc(200);

    // JSON input string.
    //
    // Using a char[], as shown here, enables the "zero-copy" mode. This mode uses
    // the minimal amount of memory because the JsonDocument stores pointers to
    // the input buffer.
    // If you use another type of input, ArduinoJson must copy the strings from
    // the input to the JsonDocument, so you need to increase the capacity of the
    // JsonDocument.

    // Deserialize the JSON document
    DeserializationError error = deserializeJson(doc, payload);

    // Test if parsing succeeds.
    if (error) {
        LOGP("deserializeJson() failed: ");
        LOGP_VAR_LN(error.f_str());
        return;
    }

    JsonObject root = doc.as<JsonObject>(); // here you have to use doc.as!!!

    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    float temperature = root[F("T")];
    //float pressure = root[F("P")];
    //int altitude = root[F("Alt")];
    int humidity = root[F("rH")];
    int light = root[F("L")];

    DEBUGP("T = ");
    DEBUGP_VAR_LN(temperature);
    //DEBUGP("P = ");
    //DEBUGP_VAR_LN(pressure);
    //DEBUGP("Alt = ");
    //DEBUGP_VAR_LN(altitude);
    DEBUGP("rH = ");
    DEBUGP_VAR_LN(humidity);
    DEBUGP("L = ");
    DEBUGP_VAR_LN(light);

    if (light > 950) rudolf.app.brightness = 8;
    else if (light > 500) rudolf.app.brightness = 16;
    else if (light > 50) rudolf.app.brightness = 32;
    else rudolf.app.brightness = 64;
#ifdef USE_PIXEL            
    pixel_strip1.setBrightness();

    meter.temperatur(temperature);
#endif

#ifdef USE_MATRIX
    matrix.setBrightness();
    
    matrix.set_msg_id(1);
    matrix.set_msg(String(F("T in = ")) + String(temperature) + F(" C"));
    matrix.set_msg_id(2);
    matrix.set_msg(String(F("rH in = ")) + String(humidity) + F(" %"));

#endif
}

void MqttClient::parse_outside(byte *payload, unsigned int length)
{
    // Allocate the JSON document
    //
    // Inside the brackets, 200 is the capacity of the memory pool in bytes.
    // Don't forget to change this value to match your JSON document.
    // Use https://arduinojson.org/v6/assistant to compute the capacity.
    StaticJsonDocument < 500 > doc;

    // StaticJsonDocument<N> allocates memory on the stack, it can be
    // replaced by DynamicJsonDocument which allocates in the heap.
    //
    // DynamicJsonDocument doc(200);

    // JSON input string.
    //
    // Using a char[], as shown here, enables the "zero-copy" mode. This mode uses
    // the minimal amount of memory because the JsonDocument stores pointers to
    // the input buffer.
    // If you use another type of input, ArduinoJson must copy the strings from
    // the input to the JsonDocument, so you need to increase the capacity of the
    // JsonDocument.

    // Deserialize the JSON document
    DeserializationError error = deserializeJson(doc, payload);

    // Test if parsing succeeds.
    if (error) {
        LOGP("deserializeJson() failed: ");
        LOGP_VAR_LN(error.f_str());
        return;
    }

    JsonObject root = doc.as<JsonObject>(); // here you have to use doc.as!!!

    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    float temperature = root[F("T")];
    //float pressure = root[F("P")];
    int altitude = root[F("Alt")];
    int humidity = root[F("rH")];
    //int light = root[F("L")];
    //int rain = root[F("R")];
    int wind = root[F("W")];

    DEBUGP("T = ");
    DEBUGP_VAR_LN(temperature);
    //DEBUGP("P = ");
    //DEBUGP_VAR_LN(pressure);
    DEBUGP("Alt = ");
    DEBUGP_VAR_LN(altitude);
    DEBUGP("rH = ");
    DEBUGP_VAR_LN(humidity);
    //DEBUGP("L = ");
    //DEBUGP_VAR_LN(light);
    //DEBUGP("R = ");
    //DEBUGP_VAR_LN(rain);
    DEBUGP("W = ");
    DEBUGP_VAR_LN(wind);

#ifdef USE_PIXEL            
    meter.temperatur(temperature);
#endif

#ifdef USE_MATRIX
    if (rudolf.app.brightness >= 32) {
        matrix.set_big_emoji_id(4);
    }

    matrix.set_msg_id(3);
    matrix.set_msg(String(F("T out = ")) + String(temperature) + F(" C"));
    matrix.set_msg_id(4);
    matrix.set_msg(String(F("rH out = ")) + String(humidity) + F(" %"));
    matrix.set_msg_id(5);
    matrix.set_msg(String(F("Alt = ")) + String(altitude) + F(" m"));
    matrix.set_msg_id(6);
    matrix.set_msg(String(F("Wind = ")) + String(wind) + F(" m/s"));

#endif
}
