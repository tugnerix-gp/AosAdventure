

#ifndef LINESENSOR_H_
#define LINESENSOR_H_

#include <Task.h>
#include "Application.h"

enum LS_STATE{
    LS_OFF_LINE,  /* Wir wissen nicht wo die Linie ist */
    LS_ON_LINE,   /* auf der Linie */
    LS_LEFT_ON,   /* halb auf der Linie, Linie geht nach links */
    LS_RIGHT_ON,  /* halb auf der Linie, Linie geht nach rechts */
    LS_LEFT_OFF,  /* nicht auf der Linie, Linie ist links */
    LS_RIGHT_OFF  /* nicht auf der Linie, Linie ist rechts */
};

class LineSensor : public Task
{
private:
public:
    bool run_test = false;
    enum LS_STATE line_state = LS_OFF_LINE;

    LineSensor():Task(TASK_INTERVAL_LINE_TEST){};
    void line_change();
    void run();
};



#endif //LINESENSOR_H_
