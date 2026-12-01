#ifndef TASK_H_
#define TASK_H_

#include <Arduino.h>


#define TASK_INTERVAL_CONTROL_PANEL (200L)  // blink RunLED, check slow Inputs
#define TASK_INTERVAL_NET_LINK (1000L * 5)   // 5 sec
#define TASK_INTERVAL_NTP (1000L * 5) // 5 sec , check link and for update
#define TASK_INTERVAL_NTP_UPDATE (1000L * 60 * 15) // 15 min, ntp request
#define TASK_INTERVAL_MQTT_RECONNECT (1000L * 60 * 2)  // 2 min, connect retries

class Task
{
private:
    virtual void run();

protected:
    // starte task sofort
    // soll ein task nicht sofot gestartet werden dann muss
    // start vor dem ersten Aufruf von loop() auf
    // false gesetzt werden.
    bool start = true;
    unsigned long previousMillis = 0;
    unsigned long interval;                 /* milliseconds interval */
    
public:
    Task(unsigned long interval);
    virtual ~Task(){};
    void loop();
};



#endif
