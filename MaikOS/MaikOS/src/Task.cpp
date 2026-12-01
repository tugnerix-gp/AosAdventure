#include "Task.h"



Task::Task(unsigned long interval)
{
    this->interval = interval;
}


void Task::loop()
{
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval || start) {
        previousMillis = currentMillis;
        run();
        // start nach run() auf false setzen
        // damit in der Anwendung festgestellt werden kann
        // ob erster Aufruf
        start = false;
    }
}

void Task::run()
{
}
