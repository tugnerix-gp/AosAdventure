#ifndef MSHELL_H_
#define MSHELL_H_

#include <Arduino.h> // wird von SimpleSerialShell.h benötigt 
#include <SimpleSerialShell.h>

class MShell
{
private:
    bool running = false;
    void addCommands();
    
public:
    void setup(bool start);
    void loop();
};


#endif
