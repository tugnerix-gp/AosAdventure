
#include "Application.h"
#include <Flags.h>
#include <BasicNetSettings.h>
#if !defined BLUEPILL
#include <Benchmark.h>
#endif
#include "Modules.h"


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
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_Ymd, &now);
    shell.PRINT("Date: ");
    shell.PRINT_VAR_LN(buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &now);
    shell.PRINT("Time: ");
    shell.PRINT_VAR_LN(buf);
    return 0;
};

void ShellCommands::setup()
{
    mshell.setup(!Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON));
    shell.addCommand(F("sysinfo"),sysinfo);
#if !defined BLUEPILL
    benchmark.addCommands();
#endif
}

