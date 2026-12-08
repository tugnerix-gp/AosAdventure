#define DEBUG

#include "Moduls.h"

void Logger::setup()
{
    start = false; //do not run imediate, so sensor values can be collected  
}

void Logger::run()
{
    struct tm now = mosrtc.getDateTime();
    int16_t year = mosrtc.year(&now);
    int8_t month = mosrtc.month(&now); 
    int8_t day = mosrtc.day(&now); 
    int8_t hour = mosrtc.hour(&now); 
    int8_t minute = mosrtc.minute(&now); 

    DEBUGP("Log Time: ");
    DEBUGP_VAR(year);
    DEBUGP("/");
    DEBUGP_VAR(month);
    DEBUGP("/");
    DEBUGP_VAR(day);
    DEBUGP(" ");
    DEBUGP_VAR(hour);
    DEBUGP(":");
    DEBUGP_VAR_LN(minute);
    
    if (index == 0){
        log_year = year;
        log_month = month;
        log_day = day;
    } else {
        if (log_day != day){
            write();
            index = 0;
            log_year = year;
            log_month = month;
            log_day = day;
        }
    }
    data[index].hours = hour;
    data[index].minutes = minute;
    data[index].temperature = barometer.get_temperature();
    data[index].pressure = barometer.get_pressure();
    data[index].altitude = barometer.get_altitude();
    data[index].humidity = humidity.get_humidity();
    data[index].temperature_2 = humidity.get_temperature();
    data[index].light_1 = analogRead(LIGHT_SENSOR_1);
    if (++index >= DATA_SAMPLES){
        write();
        index = 0;
    }
}


void Logger::write()
{
    if (!sdcard.mounted) return;

    char path[32];

    // 1. Zuerst nur den Ordnerpfad formatieren: z.B. "/2026/12"
    snprintf(path, sizeof(path), "/%d/%d", log_year, log_month);
    
    if (!sd.exists(path)){
        if (!sd.mkdir(path)) {
            DEBUGP_LN("Mkdir /year/month failed!");
            return;
        }
    }

    // 2. Danach den kompletten Dateipfad in denselben Puffer schreiben: z.B. "/2026/12/3.csv"
    snprintf(path, sizeof(path), "/%d/%d/%d.csv", log_year, log_month, log_day);
 
    file_t file;
    // open or create file - append existing file.
    if (!file.open(path, O_WRONLY | O_CREAT | O_APPEND)) {
        DEBUGP_LN("CSV data write: open fail");
        return;
    }
    
    if (file.fileSize() == 0){
        write_header(&file);
        DEBUGP_LN ("CSV header write: ok");
    }
    
    write_data(&file);
    
    file.close();
    DEBUGP_LN ("CSV data write: ok");
}

void Logger::write_header(Print * pr)
{
    pr->print(F("Time;"
                "Temperature [C];"
                "Pressure [Pa];"
                "Altitude [m];"
                "Humidity [%];"
                "Temperature_2 [C];"
                "Light [x/1024]"
                "\n"));
}


void Logger::write_data(Print * pr)
{
    for (int i = 0; i < index; ++i){
        pr->print(data[i].hours);
        pr->print(F(":"));
        pr->print(data[i].minutes);
        pr->print(F(";"));
        pr->print(data[i].temperature);
        pr->print(F(";"));
        pr->print(data[i].pressure);
        pr->print(F(";"));
        pr->print(data[i].altitude);
        pr->print(F(";"));
        pr->print(data[i].humidity);
        pr->print(F(";"));
        pr->print(data[i].temperature_2);
        pr->print(F(";"));
        pr->print(data[i].light_1);
        pr->print(F("\n"));
    }
}

