/*
 * Settings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

//#include <wdt.h>
//#include <EEPROM.h> //no EEPROM on the DUE, use an I2C EEPROM ?
//first i use only the SD Card
#include <ArduinoJson.h>
//#include <CRC.h>
#include "Modules.h"

#define JSON_DOC_SIZE 2000

void Settings::setup()
{
    if (false == read()){
        set_default();
        LOGP_LN("Use default Set.");
        // do not write as write  overrides also the set.jsn file!
        // instead try to read set.jsn file!
        // you have to save settings manually!
    }
#ifdef DEBUG_PRINT
    DEBUGP_LN("EPROM Settings:");
    print();
    DEBUGP_LN("---");
#endif    
    if (!sd_read()) {
        sd_write();
    }
#ifdef DEBUG_VERSION
    LOGP_LN("SDCARD Settings:");
    print();
    LOGP_LN("---");
#endif
}

void Settings::print()
{
    basic_net.print(&Serial);
    clients_net.print(&Serial);
    app.print(&Serial);
}


void Settings::set_default()
{
    basic_net.set_default();
    clients_net.set_default();
    app.set_default();
}


bool Settings::read()
{
    LOGP_LN("no EEPROM available");
    return false;
}

void Settings::write()
{
    sd_write();
}



bool Settings::sd_write()
{
    file_t file;

    if (!sdcard.mounted) return false;

    // open or create file - truncate existing file.
    if (!file.open("set.jsn", O_WRONLY | O_CREAT | O_TRUNC)) {
        MOS_ERROR(E_NUM_OPEN);
        LOGP_LN("SD settings write: fail");
        return false;
    }

    toJson(file);

    file.close();
    LOGP_LN("SD settings write: ok");
    return true;
}

bool Settings::sd_read()
{
    file_t file;

    if (!sdcard.mounted) goto error1;

    // open file.
    if (!file.open("set.jsn", O_RDONLY)) {
        MOS_ERROR(E_NUM_OPEN);
        goto error1;
    }

    if (!fromJson(file)) {
        goto error2;
    }

    file.close();
    LOGP_LN("SD settings read: ok");
    return true;

error2:
    file.close();
error1:
    LOGP_LN("SD settings read: fail");
    return false;
}

void Settings::toJson(Print& print)
{
    // Allocate a temporary JsonDocument
    // Don't forget to change the capacity to match your requirements.
    // Use https://arduinojson.org/assistant to compute the capacity.

    //StaticJsonDocument<JSON_DOC_SIZE> doc;
    DynamicJsonDocument doc(JSON_DOC_SIZE);
    
    JsonObject root = doc.to<JsonObject>(); // here you have to use doc.to!!!

    basic_net.toJson(root);
    clients_net.toJson(root);
    app.toJson(root);

    // Serialize JSON to buf
    int len =  serializeJsonPretty(doc, print);
    LOGP("JSON ser. ");
    LOGP_VAR_LN(len);
}


bool Settings::fromJson(Stream& input)
{
    // Allocate the JSON document
    //
    // Inside the brackets, 200 is the capacity of the memory pool in bytes.
    // Don't forget to change this value to match your JSON document.
    // Use https://arduinojson.org/v6/assistant to compute the capacity.

    //StaticJsonDocument <JSON_DOC_SIZE> doc;

    // StaticJsonDocument<N> allocates memory on the stack, it can be
    // replaced by DynamicJsonDocument which allocates in the heap.
    //

    DynamicJsonDocument doc(JSON_DOC_SIZE);

    // JSON input string.
    //
    // Using a char[], as shown here, enables the "zero-copy" mode. This mode uses
    // the minimal amount of memory because the JsonDocument stores pointers to
    // the input buffer.
    // If you use another type of input, ArduinoJson must copy the strings from
    // the input to the JsonDocument, so you need to increase the capacity of the
    // JsonDocument.
    //char json[] =
    //    "{\"mod\":\"meter\",\"func\":\"temp\",\"val\":-13}";

    // Deserialize the JSON document
    DeserializationError error = deserializeJson(doc, input);

    // Test if parsing succeeds.
    if (error) {
        LOGP("JSON E: ");
        LOGP_VAR_LN(error.f_str());
        MOS_ERROR(E_NUM_DESERIALIZE);
        return false;
    }

    JsonObject root = doc.as<JsonObject>(); // here you have to use doc.as!!!
    basic_net.fromJson(root);
    clients_net.fromJson(root);
    app.fromJson(root);
    return true;
}


void Settings::eeprom_clear()
{
    LOGP_LN("no EEPROM available");
}
