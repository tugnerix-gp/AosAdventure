
#ifndef ERROR_HANDLER_H_
#define ERROR_HANDLER_H_

#define E_NUM_SYS        0
#define E_NUM_APP        100

// do not use __FILE__ __LINE__ to save resources
#define MOS_ERROR(n)        maik.err->error(n)
#define MOS_FATAL(n)        maik.err->fatal(n)
#define MOS_RESET()         maik.err->reset()
#ifdef DEBUG_VERSION
    #define MOS_WDT_RESET() ((void)0)
#else
    #define MOS_WDT_RESET() maik.err->mos_wdt_reset()
#endif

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
    virtual void mos_wdt_reset() = 0;

    /* benutze nicht abort() oder exit(0) von der C Bibliothek
     */
    void mos_abort()
    {
        // Warten auf den WDT 
        while (1) {
            asm volatile ("nop"); // Wegoptimierung verhindern
        }
    }
};


#endif
