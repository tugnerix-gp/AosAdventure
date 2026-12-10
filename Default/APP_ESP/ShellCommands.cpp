
#include <Flags.h>
#include <BasicNetSettings.h>
#include <WifiInfoESP.h>
#include <Benchmark.h>
#include <DateTimePattern.h>
#include "Application.h"
#include "ControlPanel.h"
#include "ShellCommands.h"
#include "Settings.h"


ShellCommands commands;
MShell mshell;

static int sysinfo(int argc, char** argv)
{
    char buf[32];
    time_t now;
    tm tm;
    shell.PRINT_LN(APP_INFO_STR);
    shell.PRINT("CPU MHz: ");
    shell.PRINT_VAR_LN(F_CPU / 1000000);
    shell.PRINT("Free stack: ");
    shell.PRINT_VAR_LN(panel.freeStack());
    shell.PRINT("Free heap: ");
    shell.PRINT_VAR_LN(panel.freeHeap());
    time(&now);
    localtime_r(&now, &tm);
    strftime(buf, sizeof(buf), DATE_PATTERN_Ymd, &tm);
    shell.PRINT("Date: ");
    shell.PRINT_VAR_LN(buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &tm);
    shell.PRINT("Time: ");
    shell.PRINT_VAR_LN(buf);
    return 0;
};

void ShellCommands::setup()
{
    mshell.setup(!Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON));
    shell.addCommand(F("sysinfo"),sysinfo);
    wifiinfo.addCommands();
    wifi_net.addCommands();
    benchmark.addCommands();
}

