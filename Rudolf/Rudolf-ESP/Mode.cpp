/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <Flags.h>
#include <DebugPrint.h>
#include <RudolfAppSettings.h>
#include "Modules.h"

#define JSON_DOC_SIZE 2000

void Mode::setup()
{
#ifdef USE_MATRIX
    MethodSlot<Mode,int> methodSlot(&mode, &Mode::cycle);
    matrixIdleState.attach(methodSlot);
#endif

    if (!read()){
        LOGP_LN("MODE: use eeprom set.");
        set_name("eeprom");
    } else {
#ifdef DEBUG_PRINT
        print();
#endif
    }
}


String Mode::get_name()
{
    return String(name);
}

void Mode::set_name(String txt)
{
    txt.getBytes((unsigned char*)name, sizeof(name) - 1);
}


void Mode::print()
{
    Serial.PRINT("MODE NAME: ");
    Serial.PRINT_VAR_LN(name);
#ifdef USE_PIXEL    
    pixel_strip1.print(&Serial);
#endif
#ifdef USE_MATRIX
    matrix.print(&Serial);
#endif
}

void Mode::set_default()
{
    set_name("default");
#ifdef USE_PIXEL    
    pixel_strip1.set_default();
#endif
#ifdef USE_MATRIX
    matrix.set_default();
#endif
}

void Mode::toJson(Print& print)
{
    // Allocate a temporary JsonDocument
    // Don't forget to change the capacity to match your requirements.
    // Use https://arduinojson.org/assistant to compute the capacity.

    //StaticJsonDocument<JSON_DOC_SIZE> doc;
    DynamicJsonDocument doc(JSON_DOC_SIZE);

    panel.stackSize();
    
    JsonObject root = doc.to<JsonObject>(); // here you have to use doc.to!!!
    
    root["name"] = get_name(); 
#ifdef USE_PIXEL    
    pixel_strip1.toJson(root);
#endif
#ifdef USE_MATRIX
    matrix.toJson(root);
#endif

    // Serialize JSON to buf
    if (!serializeJson(doc, print)) {
        LOGP_LN("E: JSON serialize failed");
    }
}


bool Mode::fromJson(Stream& input)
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

    panel.stackSize();
    
    // Deserialize the JSON document
    DeserializationError error = deserializeJson(doc, input);

    // Test if parsing succeeds.
    if (error) {
        LOGP("E JSON deserialize failed: ");
        LOGP_VAR_LN(error.f_str());
        return false;
    }

    JsonObject root = doc.as<JsonObject>(); // here you have to use doc.as!!!

    const char *name = root["name"];
    if (name) set_name(name);
#ifdef USE_PIXEL    
    pixel_strip1.fromJson(root);
#endif
#ifdef USE_MATRIX
    matrix.fromJson(root);
#endif
    return true;
}


void Mode::cycle(int e)
{
    DEBUGP("cycle e=");
    DEBUGP_VAR_LN(e);
    if (Flags::get(rudolf.app.flags, APP_FLAG_MODE_CYCLE)) {
        int i = 0;
        do {
            if (++rudolf.app.mode >= MODE_COUNT) {
                rudolf.app.mode = 0;
                if (++i >= MODE_COUNT) break;
            }
        } while (!read());
    }
}


bool Mode::write()
{
    String dir("/mode");
    String path = dir + "/" + String(rudolf.app.mode) + ".jsn";

    if (!sdcard.mounted) return false;

    if (!sd.exists(dir)){
        if (!sd.mkdir(dir)) {
            LOGP_LN("Mkdir mode failed!");
            return false;
        }
    }
    
    file_t file;
    // open or create file - truncate existing file.
    if (!file.open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC)) {
        error.error(E_NUM_OPEN);
        LOGP_LN("Mode file open failed!");
        return false;
    }

    mode.toJson(file);

    file.close();
    LOGP_LN("SD mode write");
    return true;
}

bool Mode::read()
{
    String path = "/mode/" + String(rudolf.app.mode) + ".jsn";
    file_t file;

    if (!sdcard.mounted) goto error1;

    // open file.
    if (!file.open(path.c_str(), O_RDONLY)) {
        error.error(E_NUM_OPEN);
        goto error1;
    }

    if (!mode.fromJson(file)) {
        goto error2;
    }

    file.close();
    LOGP_LN("SD mode read: ok");
    return true;

error2:
    file.close();
error1:
    LOGP_LN("SD mode read: fail");
    return false;
}
