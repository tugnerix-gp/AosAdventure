#ifndef HCOM_H_
#define HCOM_H_

#include <HcomHandler.h>
#include "Lalinea.h"
#include "Lalinea_HcomData.h"

class Hcom : public HcomHandler
{
private:
 
public:
    void handle_com(uint8_t com);
    void handle_data(uint8_t type, uint8_t *data, uint8_t len);

};

#endif
