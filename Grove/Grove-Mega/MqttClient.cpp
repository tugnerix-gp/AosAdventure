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
}


