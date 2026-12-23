#define DEBUG

#include <MGui.h>
#include <MSyslog.h>
#include "Screen_system.h"
#include "Modules.h"
#include "ControlPanel.h"
#include "Network.h"
#include "Error.h"
#include "SdCard.h"
#include "Settings.h"


enum SCREEN_SYSTEM_EVENT{
    EV_B_MENU_PRESSED,
    EV_B_MENU_RELEASED,
    EV_B_LL_PLUS_PRESSED,
    EV_B_LL_PLUS_RELEASED,
    EV_B_LL_MINUS_PRESSED,
    EV_B_LL_MINUS_RELEASED,
    EV_B_CLEAR_PRESSED,
    EV_B_CLEAR_RELEASED,
    EV_B_SAVE_PRESSED,
    EV_B_SAVE_RELEASED,
    EV_B_DEFAULT_PRESSED,
    EV_B_DEFAULT_RELEASED,
    EV_SW_SDCARD_ON,
    EV_SW_SDCARD_OFF,
    EV_B_RESET_PRESSED,
    EV_B_RESET_RELEASED
};

ScreenSystem::ScreenSystem()
    :
    l_text(40, 4, CYAN, BG_COLOR, 10, 3), 
    b_menu(240+8, 8, YELLOW, 64, 64, MIcon::draw_menu, this,
           EV_B_MENU_PRESSED, EV_B_MENU_RELEASED),
    l_app(4, 80+4, MAGENTA, BG_COLOR, 10, 2),
    l_version(120+4, 80+4, MAGENTA, BG_COLOR, 15, 2),
    l_built(4, 120+4, CYAN, BG_COLOR, 20, 2),
    l_board(4, 160+4, MAGENTA, BG_COLOR, 20, 2),
    l_mem(4, 200+4, CYAN, BG_COLOR, 20, 2),
    l_loglevel(4, 240+4, MAGENTA, BG_COLOR, 10, 2),
    b_ll_plus(120+4, 240+4, CYAN, 28, 28, MIcon::draw_left, this,
           EV_B_LL_PLUS_PRESSED, EV_B_LL_PLUS_RELEASED),
    l_ll_value(160+4, 240+4, MAGENTA, FG_COLOR, 4, 3),
    b_ll_minus(240+4, 240+4, CYAN, 28, 28, MIcon::draw_right, this,
           EV_B_LL_MINUS_PRESSED, EV_B_LL_MINUS_RELEASED),
    l_eprom(4, 280+4, CYAN, BG_COLOR, 10, 2),
    b_clear(120+4, 280+4, ORANGE, 6, this, EV_B_CLEAR_PRESSED, EV_B_CLEAR_RELEASED),
    l_settings(4, 320+4, MAGENTA, BG_COLOR, 10, 2),
    b_save(120+4, 320+4, ORANGE, 6, this, EV_B_SAVE_PRESSED, EV_B_SAVE_RELEASED),
    b_default(220+4, 320+4, ORANGE, 6, this, EV_B_DEFAULT_PRESSED, EV_B_DEFAULT_RELEASED),
    l_system(4, 360+4, CYAN, BG_COLOR, 10, 2),
    b_reset(120+4, 360+4, ORANGE, 6, this, EV_B_RESET_PRESSED, EV_B_RESET_RELEASED),
    s_sdcard(4, 400, GREEN, MAGENTA, 32, this, EV_SW_SDCARD_ON, EV_SW_SDCARD_OFF, 15),
    l_status(4, 440+4, ORANGE, BG_COLOR, 25, 2)
{
    l_text.set_text(F("System"));
    l_app.set_text(F(APP_NAME));
    l_version.set_text(F(VERSION_STR));
    l_built.set_text(F(__DATE__));
    l_board.set_text(F(BOARD_NAME));
    l_loglevel.set_text(F("Loglevel:"));
    l_eprom.set_text(F("Eprom:"));
    b_clear.set_text(F("clear"));
    l_settings.set_text(F("Settings:"));
    b_save.set_text(F("save"));
    b_default.set_text(F("defalt"));
    l_system.set_text(F("System:"));
    b_reset.set_text(F("reset"));
    s_sdcard.set_text(F("SD Card"));
}

void ScreenSystem::draw()
{
    MIcon::draw_computer(4, 4, CYAN, BG_COLOR, 32);
    l_text.draw();
    b_menu.draw();
    l_app.draw();
    l_version.draw();
    l_built.draw();
    l_board.draw();
    l_mem.set_text(String(panel.freeStack())+F(" bytes free"));
    l_mem.draw();
    l_loglevel.draw();
    l_ll_value.set_text(String(settings.app.syslog_level));
    l_ll_value.draw();
    b_ll_plus.draw();
    b_ll_minus.draw();
    l_eprom.draw();
    b_clear.draw();
    l_settings.draw();
    b_save.draw();
    b_default.draw();
    l_system.draw();
    b_reset.draw();
    s_sdcard.set(sdcard.mounted);
}

void ScreenSystem::pressed(int x, int y)
{
    b_menu.pressed(x, y);
    b_ll_plus.pressed(x, y);
    b_ll_minus.pressed(x, y);
    b_clear.pressed(x, y);
    b_save.pressed(x, y);
    b_default.pressed(x, y);
    s_sdcard.pressed(x, y);
    b_reset.pressed(x, y);
}

void ScreenSystem::released(int x, int y)
{
    b_menu.released(x, y);
    b_ll_plus.released(x, y);
    b_ll_minus.released(x, y);
    b_clear.released(x, y);
    b_save.released(x, y);
    b_default.released(x, y);
    b_reset.released(x, y);
}

void ScreenSystem::action(int e)
{
    DEBUGP("Screen System Action: ");
    DEBUGP_VAR_LN(e);
    switch(e)
    {
    case EV_B_MENU_PRESSED:
        DEBUGP_LN("B Menu pressed");
        break;
    case EV_B_MENU_RELEASED:
        DEBUGP_LN("B Menu released");
        mgui.set_screen(&screen_menu);
        break;
    case EV_B_LL_PLUS_PRESSED:
        DEBUGP_LN("B LL Plus pressed");
        break;
    case EV_B_LL_PLUS_RELEASED:
        DEBUGP_LN("B LL Plus released");
        if (settings.app.syslog_level < SYS_LL_DEBUG){
            l_ll_value.set_text(String(++settings.app.syslog_level));
            l_ll_value.draw();
        }
        break;
    case EV_B_LL_MINUS_PRESSED:
        DEBUGP_LN("B LL Minus pressed");
        break;
    case EV_B_LL_MINUS_RELEASED:
        DEBUGP_LN("B LL Minus released");
        if (settings.app.syslog_level > SYS_LL_FATAL){
            l_ll_value.set_text(String(--settings.app.syslog_level));
            l_ll_value.draw();
        }
        break;
    case EV_B_CLEAR_PRESSED:
        DEBUGP_LN("B Clear pressed");
        break;
    case EV_B_CLEAR_RELEASED:
        DEBUGP_LN("B Clear released");
        l_status.set_text(F("clear eprom ..."));
        l_status.draw();
        settings.eeprom_clear();
        l_status.set_text(F("... done"));
        l_status.draw();
        break;
    case EV_B_SAVE_PRESSED:
        DEBUGP_LN("B Save pressed");
        break;
    case EV_B_SAVE_RELEASED:
        DEBUGP_LN("B Save released");
        settings.write();
        l_status.set_text(F("... settings saved!"));
        l_status.draw();
        break;
    case EV_B_DEFAULT_PRESSED:
        DEBUGP_LN("B Default pressed");
        break;
    case EV_B_DEFAULT_RELEASED:
        DEBUGP_LN("B Default released");
        settings.set_default();
        l_status.set_text(F("... set. set to default!"));
        l_status.draw();
        break;
    case EV_SW_SDCARD_ON:
        DEBUGP_LN("SW SD Card on");
        l_status.set_text(F("mount SD ..."));
        l_status.draw();
        sdcard.mount();
        delay(1000);
        l_status.set_text(F("... done"));
        l_status.draw();
        break;
    case EV_SW_SDCARD_OFF:
        DEBUGP_LN("SW SD Card off");
        l_status.set_text(F("umount SD ..."));
        l_status.draw();
        sdcard.umount();
        delay(1000);
        l_status.set_text(F("... done"));
        l_status.draw();
        break;
    case EV_B_RESET_PRESSED:
        DEBUGP_LN("B Reset pressed");
        break;
    case EV_B_RESET_RELEASED:
        DEBUGP_LN("B Reset released");
        l_status.set_text(F("reset ..."));
        l_status.draw();
        error.reset();
        break;
    default:
        DEBUGP_LN("Unknown");
        break;
    }
}
