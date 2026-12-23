
#include <Flags.h>
#include <BasicNetSettings.h>
#include <Benchmark.h>
#include "Application.h"
#include "ControlPanel.h"
#include "RTC.h"
#include "ShellCommands.h"
#include "Rant.h"
#include "Lotto.h"

ShellCommands commands;
MShell mshell;

static int sysinfo(int argc, char** argv)
{
    char buf[32];
    shell.PRINT_LN(APP_INFO_STR);
    shell.PRINT("CPU MHz: ");
    shell.PRINT_VAR_LN(F_CPU / 1000000);
    shell.PRINT("Free stack: ");
    shell.PRINT_VAR_LN(panel.freeStack());
    shell.PRINT("Free heap: ");
    shell.PRINT_VAR_LN(panel.freeHeap());
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_Ymd, &now);
    shell.PRINT("Date: ");
    shell.PRINT_VAR_LN(buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &now);
    shell.PRINT("Time: ");
    shell.PRINT_VAR_LN(buf);
    return 0;
}

static int rantsig(int argc, char** argv)
{
    if (argc == 1){
        shell.PRINT("0 : ");
        shell.PRINT_VAR(rant.zero_count);
        shell.PRINT(" | 1 : ");
        shell.PRINT_VAR_LN(rant.one_count);
    } else if (argc == 2){
        if (argv[1][0] == 'r'){
            rant.zero_count = 0;
            rant.one_count = 0;
        }
        else if (argv[1][0] == '?'){
            shell.PRINT_LN("print count");
            shell.PRINT_LN("r : reset count");
        }
    }
    return 0;
}

static int ranttest4bit_command(int argc, char** argv)
{
    if (argc == 1){
        if (commands.ranttest4bit == NULL){
            shell.PRINT_LN("not running");
        } else {
            commands.ranttest4bit->print();
        }
    } else if (argc == 2){
        if (argv[1][0] == '1'){
            if (commands.ranttest4bit == NULL){
                commands.ranttest4bit = new RantTest4Bit();
                if (commands.ranttest4bit == NULL){
                    shell.PRINT_LN("out of mem");
                } else {
                    shell.PRINT_LN("started");
                }
            } else {
                shell.PRINT_LN("running");
            }
        }
        else if (argv[1][0] == '0'){
            if (commands.ranttest4bit == NULL){
                shell.PRINT_LN("not running");
            } else {
                delete commands.ranttest4bit;
                commands.ranttest4bit = NULL;
                shell.PRINT_LN("stopped");
            }
        }
        else if (argv[1][0] == '?'){
            shell.PRINT_LN("print count");
            shell.PRINT_LN("1 : start");
            shell.PRINT_LN("0 : stop");
        }
    }

    return 0;
}

static int ranttest8bit_command(int argc, char** argv)
{
    if (argc == 1){
        if (commands.ranttest8bit == NULL){
            shell.PRINT_LN("not running");
        } else {
            commands.ranttest8bit->print();
        }
    } else if (argc == 2){
        if (argv[1][0] == '1'){
            if (commands.ranttest8bit == NULL){
                commands.ranttest8bit = new RantTest8Bit();
                if (commands.ranttest8bit == NULL){
                    shell.PRINT_LN("out of mem");
                } else {
                    shell.PRINT_LN("started");
                }
            } else {
                shell.PRINT_LN("running");
            }
        }
        else if (argv[1][0] == '0'){
            if (commands.ranttest8bit == NULL){
                shell.PRINT_LN("not running");
            } else {
                delete commands.ranttest8bit;
                commands.ranttest8bit = NULL;
                shell.PRINT_LN("stopped");
            }
        }
        else if (argv[1][0] == '?'){
            shell.PRINT_LN("print count");
            shell.PRINT_LN("1 : start");
            shell.PRINT_LN("0 : stop");
        }
    }

    return 0;
}

static int lotto(int argc, char** argv)
{
    Lotto *lotto = new Lotto();
    if (lotto != NULL){
        int i;
        for (i = 0; i < LOTTO_TIPP_SIZE - 1; ++i){
            shell.PRINT_VAR(lotto->tipp[i]);
            shell.PRINT(" , ");
        }
        shell.PRINT_VAR_LN(lotto->tipp[i]);
        delete lotto;
    } else {
        shell.PRINT_LN("out of mem");
    }
}

void ShellCommands::setup()
{
    mshell.setup(!Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON));
    shell.addCommand(F("sysinfo"),sysinfo);
    shell.addCommand(F("rantsig"),rantsig);
    shell.addCommand(F("rt4b"),ranttest4bit_command);
    shell.addCommand(F("rt8b"),ranttest8bit_command);
    shell.addCommand(F("lotto"),lotto);
}

void ShellCommands::loop()
{
    if (commands.ranttest4bit != NULL){
        commands.ranttest4bit->run();
    }
    if (commands.ranttest8bit != NULL){
        commands.ranttest8bit->run();
    }
}

