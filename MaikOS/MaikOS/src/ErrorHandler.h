
#ifndef ERROR_HANDLER_H_
#define ERROR_HANDLER_H_

#define E_NUM_SYS        0
#define E_NUM_APP        100

// do not use __FILE__ __LINE__ to save resources
#define ERROR(n)        maik.err->error(n)
#define PANIK(n)        maik.err->fatal(n)
#define RESET()         maik.err->reset()
#define WDT_TRIGGER()   maik.err->wdt_trigger()

enum SYS_E_NUM {
    E_NUM_OK = E_NUM_SYS,
    E_NUM_FAIL,
    E_NUM_MEM,
    E_NUM_HW,
    E_NUM_NET,
    E_NUM_SD_CARD,
    E_NUM_OVERFLOW,
    E_NUM_TIMEOUT,
    E_NUM_OPEN,
    E_NUM_READ,
    E_NUM_WRITE,
    E_NUM_JSON,
    E_NUM_SERIALIZE,
    E_NUM_DESERIALIZE,
    E_NUM_FLAGS,
    E_NUM_MQTT_DOMAIN,
    E_NUM_MQTT_PUBLISH,
    E_NUM_NULL
};

class ErrorHandler {

  public:
    virtual ~ErrorHandler(){};
    virtual void error(int num) = 0;
    virtual void fatal(int num) = 0;
    virtual void reset() = 0;
    virtual void wdt_trigger() = 0;
};


#endif
