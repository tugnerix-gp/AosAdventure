#define DEBUG

#include <ClientsNetSettings.h>
#include <DebugPrint.h>
#include "MqttClient.h"
#include "Modules.h"

MqttClient mqttclient;

MqttClient::MqttClient()
    :
    MQTT_Service(ethClient)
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
    DEBUGP_LN("MQTT control!");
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
    float pressure = root[F("P")];
    int altitude = root[F("Alt")];
    int humidity = root[F("rH")];
    int light = root[F("L")];

    DEBUGP("T = ");
    DEBUGP_VAR_LN(temperature);
    DEBUGP("P = ");
    DEBUGP_VAR_LN(pressure);
    DEBUGP("Alt = ");
    DEBUGP_VAR_LN(altitude);
    DEBUGP("rH = ");
    DEBUGP_VAR_LN(humidity);
    DEBUGP("L = ");
    DEBUGP_VAR_LN(light);
    screen_sensor.set_inside(temperature, altitude, humidity);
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
    float pressure = root[F("P")];
    int altitude = root[F("Alt")];
    int humidity = root[F("rH")];
    int light = root[F("L")];
    int rain = root[F("R")];
    int wind = root[F("W")];

    DEBUGP("T = ");
    DEBUGP_VAR_LN(temperature);
    DEBUGP("P = ");
    DEBUGP_VAR_LN(pressure);
    DEBUGP("Alt = ");
    DEBUGP_VAR_LN(altitude);
    DEBUGP("rH = ");
    DEBUGP_VAR_LN(humidity);
    DEBUGP("L = ");
    DEBUGP_VAR_LN(light);
    DEBUGP("R = ");
    DEBUGP_VAR_LN(rain);
    DEBUGP("W = ");
    DEBUGP_VAR_LN(wind);
    screen_sensor.set_outside(temperature, altitude, humidity, light, wind);
}
