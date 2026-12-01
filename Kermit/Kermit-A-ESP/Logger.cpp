
#include "Modules.h"

void Logger::setup()
{
    start = false; //do not run imediate, so sensor values can be collected  
}

void Logger::run()
{
    time_t now;
    tm tm;
    time(&now);
    localtime_r(&now, &tm);

    int16_t year = tm.tm_year + 1900;
    int8_t month = tm.tm_mon + 1; 
    int8_t day = tm.tm_mday;
    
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

    data[index].hours = tm.tm_hour;
    data[index].minutes = tm.tm_min;
    data[index].temperature = hcom.sensor.temperature_1;
    data[index].pressure = hcom.sensor.pressure;
    data[index].altitude = hcom.altitude;
    data[index].humidity = hcom.sensor.humidity;
    data[index].temperature_2 = hcom.sensor.temperature_2;
    hcom.calc_average();
    data[index].light_1 = hcom.average_light_1;
    data[index].light_2 = hcom.average_light_2;
    data[index].rain = hcom.average_rain;
    data[index].wind = hcom.max_wind;
    if (++index >= DATA_SAMPLES){
        write();
        index = 0;
    }
}


void Logger::write()
{

    if (!sdcard.mounted) return;

    // schreibe daten ins logfile
    // make directory "/year/month"
    String dir = "/" + String(log_year) + "/" + String(log_month);
    String path = dir + "/" + String(log_day) + ".csv";
            
    if (!sd.exists(dir)){
        if (!sd.mkdir(dir)) {
            DEBUGP_LN("Mkdir /year/month failed!");
            return;
        }
    }
    
    file_t file;
    // open or create file - append existing file.
    if (!file.open(path.c_str(), O_WRONLY | O_CREAT | O_APPEND)) {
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
                "Light_1 [x/1024];"
                "Light_2 [x/1024];"
                "Rain [x/1024];"
                "Wind [x/1024]"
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
        pr->print(F(";"));
        pr->print(data[i].light_2);
        pr->print(F(";"));
        pr->print(data[i].rain);
        pr->print(F(";"));
        pr->print(data[i].wind);
        pr->print(F("\n"));
    }
}

