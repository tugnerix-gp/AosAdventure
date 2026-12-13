
#include <DebugPrint.h>
#include "MShell.h"

static int reset(int argc, char **argv) {
    if (argc >= 2){
        if (argv[1][0] == 'a') MOS_FATAL(E_NUM_FAIL);
        else if (argv[1][0] == 'e') MOS_ERROR(E_NUM_FAIL);
        else if (argv[1][0] == 'w') {
            for(int i = 0; i < 16; ++i){
                shell.PRINT_VAR(i);
                delay(1000);
            }
        }
        else {
            shell.PRINT_LN(
                "(reset)\n"
                "a(abort)\n"
                "e(error)\n"
                "w(watchdog)");
        }
    } else {
        MOS_RESET();
    }
    return 0;
}


void MShell::addCommands()
{
    shell.addCommand(F("reset"),reset);
}

void MShell::setup(bool start)
{
    addCommands();
    if (start){
        shell.attach(Serial);  // attach to any stream...
        shell.PRINT("Set serial to NL & CR and baud = ");
        shell.PRINT_VAR_LN(DEBUG_BAUD_RATE);
        shell.PRINT_LN("Enter help for help");
        running = true;
    }
}

void MShell::loop()
{
    if (running){
        shell.executeIfInput();
    }
}
