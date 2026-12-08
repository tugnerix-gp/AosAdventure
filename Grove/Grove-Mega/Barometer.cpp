#include "Modules.h"

void Barometer::setup()
{
    if (!myBarometer.begin()) {
        DEBUGP_LN("BMP085/BMP180 nicht gefunden!");
        error.error(E_NUM_HW);
    }
}

void Barometer::run()
{
    temperature = myBarometer.readTemperature();
    pressure = myBarometer.readPressure();
    
    // Berechnet den Luftdruck auf Meereshöhe (hPa) aus deinem aktuellen Druck und deiner Seehöhe,
    // und ermittelt damit die Seehöhe über die Adafruit-Funktion:
    float seaLevelPressure = (float)(((double)101325) * pow(1 - 6.5 * settings.app.altitude / 288150, 5.255));
    altitude = myBarometer.readAltitude(seaLevelPressure);
}

float Barometer::get_temperature()
{
    return temperature;
}

float Barometer::get_pressure()
{
    return pressure;
}

float Barometer::get_pressure_hPa()
{
    return pressure / 100.0;
}

float Barometer::get_atmosphere()
{
    return pressure / 101325.0;
}

float Barometer::get_altitude()
{
    return altitude;
}
