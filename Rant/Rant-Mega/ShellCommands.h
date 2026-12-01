#ifndef SHELL_COMMANDS_H_
#define SHELL_COMMANDS_H_

#include <MShell.h>
#include "Rant_Test4bit.h"
#include "Rant_Test8bit.h"

class ShellCommands
{
private:
    
public:
    RantTest4Bit *ranttest4bit = NULL;
    RantTest8Bit *ranttest8bit = NULL;
    void setup();
    void loop();
};

extern ShellCommands commands;
extern MShell mshell;

#endif
