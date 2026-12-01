/*
 * Settings.cpp
 *
 *  ESP8266 nodemcu does not have an EEPROM, instead min 512 Bytes of Flash ROM can be used as EEPROM.
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <EEPROM.h>
#include <CRC.h>
#include <Flags.h>
#include <MaikAP-Rudolf.h>
#include "Modules.h"


#define JSON_DOC_SIZE 2000

Settings settings;

void
Settings::setup()
{
    if (!read()){
        set_default();
        LOGP_LN("Use default Set.");
        // do not write as write  overrides also the set.jsn file!
        // instead try to read set.jsn file!
        // you have to save settings manually!
    }
#ifdef DEBUG_PRINT
    print();
#endif
    if (!sd_read()) {
        // Settings file does not exist, create it!
        sd_write();
    }
#ifdef DEBUG_VERSION
    print();
#endif
    LOGP("FREE EEPROM: ");
    LOGP_VAR_LN(free_settings_mem);
}


void Settings::print()
{
    wifi_net.print(&Serial);
    basic_net.print(&Serial);
    clients_net.print(&Serial);
    rudolf.app.print(&Serial);
#ifdef USE_PIXEL
    pixel_strip1.print(&Serial);
#endif
#ifdef USE_MATRIX
    matrix.print(&Serial);
#endif
}


void Settings::set_default()
{
    wifi_net.set_default();
    basic_net.set_default();
    clients_net.set_default();
    rudolf.app.set_default();
#ifdef USE_PIXEL
    pixel_strip1.set_default();
#endif
#ifdef USE_MATRIX
    matrix.set_default();
#endif
}

int Settings::read_wifi_net(int addr)
{
    struct wifi_net data;
    unsigned long c;
    EEPROM.get(addr, data);
    addr += sizeof(data);
    EEPROM.get(addr, c);
    addr += sizeof(c);
    if (c != crc.calc((uint8_t*)&data, sizeof(data))) {
        return -1;
    }
    wifi_net.read(&data);
    return addr;
}

int Settings::read_basic_net(int addr)
{
    struct basic_net data;
    unsigned long c;
    EEPROM.get(addr, data);
    addr += sizeof(data);
    EEPROM.get(addr, c);
    addr += sizeof(c);
    if (c != crc.calc((uint8_t*)&data, sizeof(data))) {
        return -1;
    }
    basic_net.read(&data);
    return addr;
}

int Settings::read_clients_net(int addr)
{
    struct clients_net data;
    unsigned long c;
    EEPROM.get(addr, data);
    addr += sizeof(data);
    EEPROM.get(addr, c);
    addr += sizeof(c);
    if (c != crc.calc((uint8_t*)&data, sizeof(data))) {
        return -1;
    }
    clients_net.read(&data);
    return addr;
}

int Settings::read_app(int addr)
{
    struct app_settings data;
    unsigned long c;
    EEPROM.get(addr, data);
    addr += sizeof(data);
    EEPROM.get(addr, c);
    addr += sizeof(c);
    if (c != crc.calc((uint8_t*)&data, sizeof(data))) {
        return -1;
    }
    rudolf.app.read(&data);
    return addr;
}

#ifdef USE_PIXEL
int Settings::read_pixel(int addr)
{
    struct pixel_settings data;
    unsigned long c;
    EEPROM.get(addr, data);
    addr += sizeof(data);
    EEPROM.get(addr, c);
    addr += sizeof(c);
    if (c != crc.calc((uint8_t*)&data, sizeof(data))) {
        return -1;
    }
    pixel_strip1.read(&data);
    return addr;
}
#endif

#ifdef USE_MATRIX
int Settings::read_matrix(int addr)
{
    struct matrix_settings data;
    unsigned long c;
    EEPROM.get(addr, data);
    addr += sizeof(data);
    EEPROM.get(addr, c);
    addr += sizeof(c);
    if (c != crc.calc((uint8_t*)&data, sizeof(data))) {
        return -1;
    }
    matrix.read(&data);
    return addr;
}
#endif

bool Settings::read()
{
    int addr = 0;
    EEPROM.begin(EEPROM_SIZE);
    addr = read_wifi_net(addr);
    if (addr < 0) goto error;
    addr = read_basic_net(addr);
    if (addr < 0) goto error;
    addr = read_clients_net(addr);
    if (addr < 0) goto error;
    addr = read_app(addr);
    if (addr < 0) goto error;
#ifdef USE_PIXEL
    addr = read_pixel(addr);
    if (addr < 0) goto error;
#endif
#ifdef USE_MATRIX
    addr = read_matrix(addr);
    if (addr < 0) goto error;
#endif
    EEPROM.end();
    free_settings_mem = EEPROM_SIZE - addr;
    LOGP_LN("EEPROM Set. read CRC ok");
    return true;
error:
    EEPROM.end();
    LOGP_LN("E: EEPROM Set. read CRC wrong");
    return false;
}



int Settings::write_wifi_net(int addr)
{
    struct wifi_net data;
    wifi_net.write(&data);
    unsigned long c = crc.calc((uint8_t*)&data, sizeof(data));
    EEPROM.put(addr, data);
    addr += sizeof(data);
    EEPROM.put(addr, c);
    addr += sizeof(c);
    return addr;
}

int Settings::write_basic_net(int addr)
{
    struct basic_net data;
    basic_net.write(&data);
    unsigned long c = crc.calc((uint8_t*)&data, sizeof(data));
    EEPROM.put(addr, data);
    addr += sizeof(data);
    EEPROM.put(addr, c);
    addr += sizeof(c);
    return addr;
}

int Settings::write_clients_net(int addr)
{
    struct clients_net data;
    clients_net.write(&data);
    unsigned long c = crc.calc((uint8_t*)&data, sizeof(data));
    EEPROM.put(addr, data);
    addr += sizeof(data);
    EEPROM.put(addr, c);
    addr += sizeof(c);
    return addr;
}

int Settings::write_app(int addr)
{
    struct app_settings data;
    rudolf.app.write(&data);
    unsigned long c = crc.calc((uint8_t*)&data, sizeof(data));
    EEPROM.put(addr, data);
    addr += sizeof(data);
    EEPROM.put(addr, c);
    addr += sizeof(c);
    return addr;
}

#ifdef USE_PIXEL
int Settings::write_pixel(int addr)
{
    struct pixel_settings data;
    pixel_strip1.write(&data);
    unsigned long c = crc.calc((uint8_t*)&data, sizeof(data));
    EEPROM.put(addr, data);
    addr += sizeof(data);
    EEPROM.put(addr, c);
    addr += sizeof(c);
    return addr;
}
#endif

#ifdef USE_MATRIX
int Settings::write_matrix(int addr)
{
    struct matrix_settings data;
    matrix.write(&data);
    unsigned long c = crc.calc((uint8_t*)&data, sizeof(data));
    EEPROM.put(addr, data);
    addr += sizeof(data);
    EEPROM.put(addr, c);
    addr += sizeof(c);
    return addr;
}
#endif

void Settings::write()
{
    int addr = 0;
    EEPROM.begin(EEPROM_SIZE);
    addr = write_wifi_net(addr);
    addr = write_basic_net(addr);
    addr = write_clients_net(addr);
    addr = write_app(addr);
#ifdef USE_PIXEL
    addr = write_pixel(addr);
#endif
#ifdef USE_MATRIX
    addr = write_matrix(addr);
#endif
    EEPROM.commit();
    EEPROM.end();
    sd_write();
    LOGP_LN("EEPROM Set written");
}


bool Settings::sd_write()
{
    file_t file;

    if (!sdcard.mounted) return false;

    // open or create file - truncate existing file.
    if (!file.open("set.jsn", O_WRONLY | O_CREAT | O_TRUNC)) {
        ERROR(E_NUM_OPEN);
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
        ERROR(E_NUM_OPEN);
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

    panel.stackSize();
    
    JsonObject root = doc.to<JsonObject>(); // here you have to use doc.to!!!
    
    wifi_net.toJson(root);
    basic_net.toJson(root);
    clients_net.toJson(root);
    rudolf.app.toJson(root);

    // Serialize JSON to buf
    if (!serializeJsonPretty(doc, print)) {
        LOGP_LN("E: JSON serialize failed");
    }
    print.PRINT("\n");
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
    wifi_net.fromJson(root);
    basic_net.fromJson(root);
    clients_net.fromJson(root);
    rudolf.app.fromJson(root);
    return true;
}


void Settings::eeprom_clear()
{
    LOGP_LN("Clear EEPROM!");
    EEPROM.begin(EEPROM_SIZE);
    for (size_t i = 0 ; i < EEPROM.length() ; i++) {
        EEPROM.write(i, 0);
        WDT_TRIGGER();
    }
    EEPROM.commit();
    EEPROM.end();
    LOGP_LN("Clear EEPROM done!");
}
