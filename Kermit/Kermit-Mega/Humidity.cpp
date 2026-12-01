
//#include <Wire.h>
#include "Moduls.h"

Humidity::Humidity()
    :
    Task(TASK_INTERVAL_HUMIDITY),   // sensor values may be 2 seconds old
    dht(DHT_PIN_1, DHTTYPE)
{

}


void Humidity::setup()
{
    dht.begin();
}

void Humidity::run()
{
    // Reading temperature or humidity takes about 250 milliseconds!
    // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)

    if (dht.readTempAndHumidity(temp_hum_val)) {
        error.error(E_NUM_HUMIDITY);
    }
}

float Humidity::get_humidity()
{
    return temp_hum_val[0];     // Luftfeuchtigkeit in %
}

float Humidity::get_temperature()
{
    return temp_hum_val[1];     // Temperatur in °C
}
