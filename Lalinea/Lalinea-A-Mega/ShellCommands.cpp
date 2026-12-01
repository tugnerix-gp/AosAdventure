
#include <Flags.h>
#include "Moduls.h"
#include "ShellCommands.h"


ShellCommands commands;
MShell mshell;

static int sysinfo(int argc, char** argv)
{
    char buf[32];
    shell.PRINT_LN(APP_INFO_STR);
    shell.PRINT("CPU MHz: ");
    shell.PRINT_VAR_LN(F_CPU / 1000000);
    shell.PRINT("Free mem: ");
    shell.PRINT_VAR_LN(panel.freeRam());
    return 0;
}

void ShellCommands::setup()
{
    mshell.setup(true);
    shell.addCommand(F("sysinfo"),sysinfo);
}

