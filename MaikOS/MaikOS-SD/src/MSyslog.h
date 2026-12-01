#ifndef MSYSLOG_H_
#define MSYSLOG_H_

#include "MOS_SDCard.h"

enum SYSLOG_LEVEL
{
    SYS_LL_FATAL,
    SYS_LL_ERROR,
    SYS_LL_WARN,
    SYS_LL_INFO,
    SYS_LL_DEBUG
};

class MSyslog
{
private:
    int8_t level = SYS_LL_INFO; // must be INFO!

    boolean begin(const char* level);

    void addCommands();

protected:

    virtual void write_date_time() = 0;
    
public:
    file_t file;

    boolean fatal();
    boolean error();
    boolean warn();
    boolean info();
    boolean debug();

    void end();

    void setup();
    void cleanup();

    void set_level(int8_t level);
    int8_t get_level();
    void inc_level();
    void dec_level();

};


#endif
