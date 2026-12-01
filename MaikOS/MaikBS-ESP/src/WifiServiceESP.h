/*
 * WifiServiceESP.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef WIFI_SERVICE_ESP_H_
#define WIFI_SERVICE_ESP_H_

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <Task.h>
#include <NetService.h>
#include <WifiNetSettings.h>

class WIFI_Service : public NET_Service, public Task
{
private:
    void timed_on();
    void timed_off();
    void connect();
    void run();

protected:
    virtual void start();
    virtual void stop();
    
public:
    bool wifi_on = false;
    bool mdns_started = false;

    WIFI_Service():Task(TASK_INTERVAL_NET_LINK){};
    void setup();
    void loop();

};

#endif
