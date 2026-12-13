
#include <DebugPrint.h>
#include <Arduino.h>
#include <SimpleSerialShell.h>
#include <MOS_Boards.h>
#include "MaikOS_SD.h"
#include "MOS_SDCard.h"


sd_t sd;
//static file_t pwd_file;
static String pwd_path;

bool readline(file_t *file, char *buf, int max, int *len)
{
    int readed = 0;
    int c;
    bool eof = false;
    while(readed < max - 1){
        c = file->read();
        if (c == EOF) { eof = true; break; }
        if (c == '\n') break;
        if (c == '\r') continue;
        buf[readed] = (char)c;
        ++readed;
    }
    buf[readed] = '\0';
    *len = readed;
    return readed == 0 ? eof : false;
}





static int pwd_cmd(int argc, char **argv)
{
    shell.PRINT_VAR_LN(pwd_path);
    return 0;
}


static void ls_help(String path) {
    if (sd.exists(path)){
        auto dir = sd.open(path.c_str());
    
        if (dir.isDirectory())
            dir.ls(&shell, LS_SIZE /*| LS_DATE*/);
        else {
            shell.PRINT_VAR(path);
            shell.PRINT_LN(" is not a dir");
        }
        dir.close();
    }else {
        shell.PRINT_VAR(path);
        shell.PRINT_LN(" does not exist");
    }
}

// List of files off current directory
static int ls_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];

        if (path[0] == '/')
            ls_help(path);
        else
            ls_help(pwd_path + String(path));
    } else  {
        ls_help(pwd_path);
    }
    return 0;
}


static void cd_help(String path) {
    if (sd.exists(path)) {
        auto dir = sd.open(path.c_str(), O_RDONLY);
        
        if (dir.isDirectory())
        {
            if (path.endsWith("/"))
                pwd_path = path;
            else
                pwd_path = path + "/";
        }
        else
        {
            shell.PRINT_VAR(path);
            shell.PRINT_LN(" is not a dir");
        }
        dir.close();
    } else {
        shell.PRINT_VAR(path);
        shell.PRINT_LN(" does not exist");
    }
}

// Change volume working directory
static int cd_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];

        if (path[0] == '/')
            cd_help(path);
        else
            cd_help(pwd_path + String(path));
    } else {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}


static void mk_help(String path) {
    if (!sd.exists(path)) {
        auto file = sd.open(path.c_str(), O_WRONLY | O_CREAT);
        file.close();
        
        if (sd.exists(path)) {
            shell.PRINT("created ");
            shell.PRINT_VAR_LN(path);
        } else {
            shell.PRINT("failed to create ");
            shell.PRINT_VAR_LN(path);
        }
    }  else  {
        shell.PRINT_VAR(path);
        shell.PRINT_LN(" already exists");
    }
}

// Create a new empty file.
static int mk_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];

        if (path[0] == '/')
            mk_help(path);
        else
            mk_help(pwd_path + String(path));
    } else {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}

    
static void mkdir_help(String path) {
    if (!sd.exists(path))
    {
        sd.mkdir(path);
        
        if (sd.exists(path))
        {
            shell.PRINT_VAR(path);
            shell.PRINT_LN(" created");
        }
        else
        {
            shell.PRINT("failed to create: ");
            shell.PRINT_VAR_LN(path);
        }
    }
    else
    {
        shell.PRINT_VAR(path);
        shell.PRINT_LN(" already exists");
    }
}

// Create a new folder.
static int mkdir_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];

        if (path[0] == '/')
            mkdir_help(path);
        else
            mkdir_help(pwd_path + String(path));
    } else {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}


static void rm_help(String path) {
    if (sd.exists(path))
    {
        auto file = sd.open(path.c_str(), O_RDONLY);
        
        if (file.isDirectory())
        {
            file.close();
            shell.PRINT_VAR(path);
            shell.PRINT_LN(" is not a file");
        }
        else
        {
            file.close();
            sd.remove(path);
        }
        if (!sd.exists(path))
        {
            shell.PRINT("deleted ");
            shell.PRINT_VAR_LN(path);
        }
        else
        {
            shell.PRINT("failed to delete ");
            shell.PRINT_VAR_LN(path);
        }
    }
    else
    {
        shell.PRINT_VAR(path);
        shell.PRINT_LN(" not found");
    }
}

// Remove file from current directory.
static int rm_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];

        if (path[0] == '/')
            rm_help(path);
        else
            rm_help(pwd_path + String(path));
    }
    else
    {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}


static void rmdir_help(String path) {
    if (sd.exists(path))
    {
        auto dir = sd.open(path.c_str(), O_RDONLY);
        
        if (dir.isDirectory())
        {
            dir.close();
            sd.rmdir(path);
        }
        else
        {
            dir.close();
            shell.PRINT_VAR(path);
            shell.PRINT_LN(" is not a dir");
        }
        if (!sd.exists(path))
        {
            shell.PRINT("deleted ");
            shell.PRINT_VAR_LN(path);
        }
        else
        {
            shell.PRINT("failed to delete ");
            shell.PRINT_VAR_LN(path);
        }
    }
    else
    {
        shell.PRINT_VAR(path);
        shell.PRINT_LN(" not found");
    }
}

// Remove folder from current directory.
static int rmdir_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];

        if (path[0] == '/')
            rmdir_help(path);
        else
            rmdir_help(pwd_path + String(path));
    }
    else
    {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}



static void cp_help(String src_path, String dest_path) {
    file_t src, dest;
    
    if (!src.open(src_path.c_str(), O_RDONLY)) {
        goto error1;
    }
    if (!dest.open(dest_path.c_str(), O_WRONLY | O_CREAT)) {
        goto error2;
    }
    int c;
    while((c = src.read()) != EOF){
        dest.write(c);
    }
    src.close();
    dest.close();
    shell.PRINT_LN("file copied");
    return;
error2:
    src.close();
error1:    
    shell.PRINT("copy ");
    shell.PRINT_VAR(src_path);
    shell.PRINT_LN(" to ");
    shell.PRINT_VAR(dest_path);
    shell.PRINT_LN(" failed");
}

static int cp_cmd(int argc, char **argv) {
    if (argc >= 3){
        char* src_path = argv[1];
        char* dest_path = argv[2];

        cp_help(
            src_path[0] == '/' ? src_path : pwd_path + String(src_path),
            dest_path[0] == '/' ? dest_path : pwd_path + String(dest_path)
            );
    } else {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}



static void rd_help(String path) {
    file_t src;
    if (!src.open(path.c_str(), O_RDONLY)) {
        shell.PRINT("failed to read ");
        shell.PRINT_VAR_LN(path);
        return;
    }

    int c;
    while((c = src.read()) != EOF){
        shell.write(c);
    }

    src.close();
}

static int rd_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];
        
        if (path[0] == '/')
            rd_help(path);
        else
            rd_help(pwd_path + String(path));
    
    } else {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}


static void wr_help(String path) {
    file_t dest;
    if (!dest.open(path.c_str(), O_WRONLY | O_CREAT | O_APPEND)) {
        shell.PRINT("failed to write ");
        shell.PRINT_VAR_LN(path);
        return;
    }

    int c;
    c = shell.read(); // read '\n'
    shell.PRINT_VAR((char)c);
    while(((c = shell.read())) != '\n'){
        if (c != EOF){
            shell.PRINT_VAR((char)c);
            dest.write(c);
        } else {
            MOS_WDT_RESET();
            delay(1000);
        }
    }
    shell.PRINT_VAR((char)c);
    dest.write(c);

    dest.close();
}

static int wr_cmd(int argc, char **argv) {
    if (argc >= 2){
        char* path = argv[1];
        
        if (path[0] == '/')
            wr_help(path);
        else
            wr_help(pwd_path + String(path));
    
    } else {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}



static void mv_help(String src_path, String dest_path) {
    if (!sd.rename(src_path, dest_path)) {
        shell.PRINT_LN("mv failed");
    }
}

static int mv_cmd(int argc, char **argv) {
    if (argc >= 3){
        char* src_path = argv[1];
        char* dest_path = argv[2];
        
        mv_help(
            src_path[0] == '/' ? src_path : pwd_path + String(src_path),
            dest_path[0] == '/' ? dest_path : pwd_path + String(dest_path)
            );
    
    } else {
        shell.PRINT_LN("miss arg");
    }
    return 0;
}


static int sd_info_cmd(int argc, char **argv) {
    maik_sd.sdcard->print_info(shell);
    return 0;
}

static int mount_cmd(int argc, char **argv) {
    maik_sd.sdcard->mount();
    return 0;
}

static int umount_cmd(int argc, char **argv) {
    maik_sd.sdcard->umount();
    return 0;
}




void MOS_SDCard::setup(SdSpiConfig *config)
{
    LOGP_LN("SdFat version: " SD_FAT_VERSION_STR);
    this->config = config;
    pwd_path = "/";
    mount();
}


void MOS_SDCard::mount()
{
    if (mounted == false){
        uint32_t t = millis();
        if (!sd.begin(*config)) {
            LOGP("E: SD  initialization failed.\n"
                 "Do not reformat the card!\n");
            if (isSpi(*config)) {
                DEBUGP("Is SD_CS_PIN set to the correct value?\n"
                       "Does another SPI device need to be disabled?\n");
            }
            errorPrint(Serial);
            return;
        }
        t = millis() - t;
        LOGP("SD init time: ");
        LOGP_VAR(t);
        LOGP_LN(" ms");
        mounted = true;
        LOGP_LN("SD: mounted!");
    }
}


void MOS_SDCard::umount()
{
    if (mounted == true){
        mounted = false;
#if defined SDFAT_ORIGINAL
        //sd.end(); // Arduino due hangs if sd.end() is called!
#endif
        LOGP_LN("SD: unmounted!");
    }
}

static int format(int argc, char **argv)
{
// SdCardFactory constructs and initializes the appropriate card.
    SdCardFactory cardFactory;
// Pointer to generic SD card.
    SdCard* m_card = nullptr;

    FatFormatter fatFormatter;

    uint32_t cardSectorCount = 0;
    uint8_t *sectorBuffer = 0;
    bool rtn = 0;
    
    sectorBuffer = (uint8_t*)malloc(512);

    if (!sectorBuffer){
        MOS_ERROR(E_NUM_MEM);
        goto error1;
    }

    // Select and initialize proper card driver.
    m_card = cardFactory.newCard(*(maik_sd.sdcard->config));
    if (!m_card || m_card->errorCode()) {
        MOS_ERROR(E_NUM_SD_CARD);
        goto error2;
    }

    cardSectorCount = m_card->sectorCount();
    if (!cardSectorCount) {
        MOS_ERROR(E_NUM_SD_CARD);
        goto error2;
    }

    rtn = fatFormatter.format(m_card, sectorBuffer, &shell);

    if (!rtn) {
        MOS_ERROR(E_NUM_SD_CARD);
        goto error2;
    }

    free(sectorBuffer);
    shell.PRINT_LN("SD-Card formated");
    return 0;
    
error2:    
    free(sectorBuffer);
error1:
    shell.PRINT_LN("Format SD-Card failed");
    return -1;
}



void MOS_SDCard::addCommands()
{
    shell.addCommand(F("pwd"),pwd_cmd);
    shell.addCommand(F("ls"),ls_cmd);
    shell.addCommand(F("cd"),cd_cmd);
    shell.addCommand(F("mk"),mk_cmd);
    shell.addCommand(F("mkdir"),mkdir_cmd);
    shell.addCommand(F("rm"),rm_cmd);
    shell.addCommand(F("rmdir"),rmdir_cmd);
    shell.addCommand(F("cp"),cp_cmd);
    shell.addCommand(F("rd"),rd_cmd);
    shell.addCommand(F("wr"),wr_cmd);
    shell.addCommand(F("mv"),mv_cmd);
    shell.addCommand(F("sdinfo"),sd_info_cmd);
    shell.addCommand(F("mount"),mount_cmd);
    shell.addCommand(F("umount"),umount_cmd);
    shell.addCommand(F("format"),format);
}
