/*
 * WifiService.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef WIFI_SERVICE_RP2040_H_
#define WIFI_SERVICE_RP2040_H_

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <Task.h>
#include <NetService.h>
#include <WifiNetSettings.h>

#define MAX_TIMEOUT_CNT 10

class WIFI_Service : public NET_Service, public Task
{
private:
    unsigned int timeout_cnt = 0;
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
