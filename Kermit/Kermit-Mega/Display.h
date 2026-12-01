/*
 * Display.h
 *
 *  Created on: 25.07.2023
 *      Author: maik
 */

#ifndef DISPLAY_H_
#define DISPLAY_H_

#include <Task.h>
#include "Kermit.h"

class Display : public Task
{
private:
    void run();
    
public:

    Display():Task(TASK_INTERVAL_DISPLAY){}; // alle 5 min Daten an das Display senden
};

#endif
