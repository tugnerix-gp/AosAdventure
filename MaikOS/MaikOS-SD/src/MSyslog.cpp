#define DEBUG

#include <Arduino.h>
#include <DebugPrint.h>
#include <SimpleSerialShell.h>
#include <MaikOS_SD.h>
#include <stdarg.h>
#include <MOS_Boards.h>
#include "MSyslog.h"

//#define BUF_SIZE 128

static void print_ll()
{
    shell.PRINT("Log Level = ");
    switch (maik_sd.syslog->get_level())
    {
    case SYS_LL_FATAL:
        shell.PRINT_LN("FATAL");
        break;
    case SYS_LL_ERROR:
        shell.PRINT_LN("ERROR");
        break;
    case SYS_LL_WARN:
        shell.PRINT_LN("WARN");
        break;
    case SYS_LL_INFO:
        shell.PRINT_LN("INFO");
        break;
    case SYS_LL_DEBUG:
        shell.PRINT_LN("DEBUG");
        break;
    default:
        shell.PRINT_LN("?");
        break;
    }
};

// print or change Log Level
static int ll(int argc, char **argv) {
    if (argc == 1) {
    } else if (argc == 2){
        if (argv[1][0] == '+') maik_sd.syslog->inc_level();
        else if (argv[1][0] == '-') maik_sd.syslog->dec_level();
        else shell.PRINT_LN("use + or -");
    } else {
        shell.PRINT_LN("use + or -");
    }
    print_ll();

    return 0;
}

void MSyslog::addCommands()
{
    shell.addCommand(F("ll"),ll);
} 


boolean MSyslog::fatal()
{
    return begin("-F-");
}

boolean MSyslog::error()
{
    if (level < SYS_LL_ERROR) return false;
    return begin("-E-");
}

boolean MSyslog::warn()
{
    if (level < SYS_LL_WARN) return false;
    return begin("-W-");
}

boolean MSyslog::info()
{
    if (level < SYS_LL_INFO) return false;
    return begin("-I-");
}

boolean MSyslog::debug()
{
    if (level < SYS_LL_DEBUG) return false;
    return begin("-D-");
}

boolean MSyslog::begin(const char* level)
{
    if (!maik_sd.sdcard->mounted) return false;
    if (!file.isOpen()) return false;
    write_date_time();
    file.PRINT_VAR(millis());
    file.PRINT(";");
    file.PRINT_VAR(level);
    file.PRINT(";");
    return true;
}

void MSyslog::end()
{
    file.PRINT("\n");
    file.flush();
}


void MSyslog::setup()
{
    if (!maik_sd.sdcard->mounted) return;

    // open or create file - append existing file.
    // Leading "/" is importand! Otherwise open fails! 
    if (!file.open("/syslog.csv", O_WRONLY | O_CREAT | O_APPEND)) {
        DEBUGP_LN("/syslog.csv open failed");
        return;
    }
    
    if (file.fileSize() == 0){
        file.PRINT_LN("Date;"
                      "Time;"
                      "Ticks[ms];"
                      "Level;"
                      "Msg;");
    }
    if (warn()){
        file.PRINT("----- RESET -----");
        end();
    }
    addCommands();
}

void MSyslog::set_level(int8_t level)
{
    if (level < SYS_LL_FATAL) level = SYS_LL_FATAL; 
    else if (level > SYS_LL_DEBUG) level = SYS_LL_DEBUG; 
    if (info()){
        file.PRINT("Syslog set LL: ");
        file.PRINT_VAR(level);
        end();
    }
    this->level = level;
}

int8_t MSyslog::get_level()
{
    return level;
}

void MSyslog::inc_level()
{
    set_level(++level);
}

void MSyslog::dec_level()
{
    set_level(--level);
}

void MSyslog::cleanup()
{
    if (!maik_sd.sdcard->mounted) return;
    if (!file.isOpen()) return;
    file.flush();
    file.close();
}
