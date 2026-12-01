
#include <Flags.h>
#include "Application.h"
#include "ShellCommands.h"
#include "ControlPanel.h"
#include "Settings.h"


ShellCommands commands;
MShell mshell;

static int sysinfo(int argc, char** argv)
{
    shell.PRINT_LN(APP_INFO_STR);
    shell.PRINT("CPU MHz: ");
    shell.PRINT_VAR_LN(F_CPU / 1000000);
    shell.PRINT("Free mem: ");
    shell.PRINT_VAR_LN(panel.freeRam());
    return 0;
};

static int save(int argc, char **argv) {
    settings.write();
    return 0;
}

static int dummy(int argc, char **argv) {
    if (argc > 1){
        settings.app.dummy = atoi(argv[1]);
    }
    shell.PRINT("Dummy = ");
    shell.PRINT_VAR_LN(settings.app.dummy);
    return 0;
}

void ShellCommands::setup()
{
    mshell.setup(true);
    shell.addCommand(F("sysinfo"),sysinfo);
    shell.addCommand(F("save"),save);
    shell.addCommand(F("dummy"),dummy);
}
