/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <Flags.h>
#include <DebugPrint.h>
#include <MaikAP-Rudolf.h>
#include <RudolfAppSettings.h>
#include "Moduls.h"

#define JSON_DOC_SIZE 1200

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
#ifdef USE_GRB
    grb_strip1.print(&Serial);
#endif
#ifdef USE_PIXEL    
    pixel_strip1.print(&Serial);
#endif
#ifdef USE_MATRIX
    matrix.print(&Serial);
#endif
}

void Mode::set_default()
{
    set_name(F("default"));
#ifdef USE_GRB
    grb_strip1.set_default();
#endif
#ifdef USE_PIXEL
    pixel_strip1.set_default();
#endif
#ifdef USE_MATRIX
    matrix.set_default();
#endif
}

#ifdef USE_GRB
void Mode::write_grb(Print& print)
{
    struct grb_settings data;
    grb_strip1.write(&data);
    print.write((char*)&data, sizeof(data));
}

bool Mode::read_grb(Stream& input)
{
    struct grb_settings data;
    int l = input.readBytes((char*)&data, sizeof(data));
    if (l != sizeof(data)) return false;
    grb_strip1.read(&data);
    return true;
}
#endif

#ifdef USE_PIXEL
void Mode::write_pixel(Print& print)
{
    struct pixel_settings data;
    pixel_strip1.write(&data);
    print.write((char*)&data, sizeof(data));
}

bool Mode::read_pixel(Stream& input)
{
    struct pixel_settings data;
    int l = input.readBytes((char*)&data, sizeof(data));
    if (l != sizeof(data)) return false;
    pixel_strip1.read(&data);
    return true;
}
#endif

#ifdef USE_MATRIX
void Mode::write_matrix(Print& print)
{
    struct matrix_settings data;
    matrix.write(&data);
    print.write((char*)&data, sizeof(data));
}

bool Mode::read_matrix(Stream& input)
{
    struct matrix_settings data;
    int l = input.readBytes((char*)&data, sizeof(data));
    if (l != sizeof(data)) return false;
    matrix.read(&data);
    return true;
}
#endif

void Mode::toBin(Print& print)
{
    print.write(name, sizeof(name));
#ifdef USE_GRB
    write_grb(print);
#endif
#ifdef USE_PIXEL
    write_pixel(print);
#endif
#ifdef USE_MATRIX
    write_matrix(print);
#endif
}

bool Mode::fromBin(Stream& input)
{
    int l = input.readBytes(name, sizeof(name));
    if (l != sizeof(name)) return false;
#ifdef USE_GRB
    if (!read_grb(input))return false;
#endif
#ifdef USE_PIXEL
    if (!read_pixel(input))return false;
#endif
#ifdef USE_MATRIX
    if (!read_matrix(input))return false;
#endif
    return true;
}


void Mode::toJson(Print& print)
{
    // Allocate a temporary JsonDocument
    // Don't forget to change the capacity to match your requirements.
    // Use https://arduinojson.org/assistant to compute the capacity.

    //StaticJsonDocument<JSON_DOC_SIZE> doc;
    DynamicJsonDocument doc(JSON_DOC_SIZE);
 
    JsonObject root = doc.to<JsonObject>(); // here you have to use doc.to!!!

    root[F("name")] = get_name(); 
#ifdef USE_GRB
    grb_strip1.toJson(root);
#endif
#ifdef USE_PIXEL
    pixel_strip1.toJson(root);
#endif
#ifdef USE_MATRIX    
    matrix.toJson(root);
#endif
    
    // Serialize JSON to buf
    //if (!serializeJsonPretty(doc, print)) {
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

    // Deserialize the JSON document
    DeserializationError error = deserializeJson(doc, input);

    // Test if parsing succeeds.
    if (error) {
        LOGP("E JSON deserialize failed: ");
        LOGP_VAR_LN(error.f_str());
        return false;
    }

    JsonObject root = doc.as<JsonObject>(); // here you have to use doc.as!!!

    const char *name = root[F("name")];
    if (name) set_name(name);
#ifdef USE_GRB
    grb_strip1.fromJson(root);
#endif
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
    String path = dir + "/" + String(rudolf.app.mode) + ".bin";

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

    mode.toBin(file);

    file.close();
    LOGP_LN("SD mode write");
    return true;
}

bool Mode::read()
{
    String path = "/mode/" + String(rudolf.app.mode) + ".bin";
    file_t file;

    if (!sdcard.mounted) goto error1;

    // open file.
    if (!file.open(path.c_str(), O_RDONLY)) {
        error.error(E_NUM_OPEN);
        goto error1;
    }

    if (!mode.fromBin(file)) {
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
