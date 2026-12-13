
#ifndef ERROR_H_
#define ERROR_H_

#include "ErrorHandler.h"

class Error : public ErrorHandler
{

private:
    
public:
    void error(int num);
    void fatal(int num);
    void reset();
    void mos_wdt_reset();

};




#endif                          // ERROR_H_
