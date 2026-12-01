/*
 * Humidity.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef HUMIDITY_H_
#define HUMIDITY_H_

#include <Task.h>
#include <DHT.h>
#include "Kermit-Sensor.h"

// Uncomment whatever type you're using!
//#define DHTTYPE DHT11   // DHT 11
//#define DHTTYPE DHT22   // DHT 22  (AM2302)
//#define DHTTYPE DHT21   // DHT 21  (AM2301)
//#define DHTTYPE DHT10   // DHT 10
#define DHTTYPE DHT20           // DHT 20

/*Notice: The DHT10 and DHT20 is different from other DHT* sensor ,it uses i2c interface rather than one wire*/
/*So it doesn't require a pin.*/
//DHT dht(DHT_PIN, DHTTYPE);   //   DHT11 DHT21 DHT22
//DHT dht(DHTTYPE);         //   DHT10 DHT20 don't need to define Pin

// Connect pin 1 (on the left) of the sensor to +5V
// Connect pin 2 of the sensor to whatever your DHTPIN is
// Connect pin 4 (on the right) of the sensor to GROUND
// Connect a 10K resistor from pin 2 (data) to pin 1 (power) of the sensor

class Humidity : public Task
{
  private:
    float temp_hum_val[2] = { 0 };
    DHT dht;

    void run();

  public:
    Humidity();
    void setup();
    float get_humidity();
    float get_temperature();

};


#endif                          /* HUMIDITY_H_ */
