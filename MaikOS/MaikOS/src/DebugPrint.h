#ifndef DEBUG_PRINT_H_
#define DEBUG_PRINT_H_

#include "MaikOS.h"

// DEBUG_VERSION has to be switched on/off in Options.h!

// #define DEBUG at the beginning in the *.cpp Files!

// global debug switch:
// if DEBUG_VERSION is defined
// LOGP and ASSERT is used 

// local debug switch: 
// if DEBUG_VERSION and DEBUG are defined
// and DEBUGP is used


#ifdef DEBUG_VERSION
#ifdef DEBUG
#define DEBUG_PRINT
#endif
#endif

#define DEBUG_BAUD_RATE SLOW_BAUD_RATE

#ifdef DEBUG_PRINT   
// DEBUGP ist switched on/off with DEBUG switch per .c file for debug version.
#define DEBUGP(txt)  Serial.print(F(txt))
#define DEBUGP_LN(txt)  Serial.println(F(txt))
#define DEBUGP_VAR(var)  Serial.print(var)
#define DEBUGP_VAR_LN(var)  Serial.println(var)
#define DEBUGP_FMT(var, fmt)  Serial.print(var, fmt)
#define DEBUGP_FMT_LN(var, fmt)  Serial.println(var, fmt)
//#define DEBUG_PRINTF(...)  Serial.printf(__VA_ARGS__)
#else
// DEBUGP ist switched off for release version
#define DEBUGP(txt)
#define DEBUGP_LN(txt)
#define DEBUGP_VAR(var)
#define DEBUGP_VAR_LN(var)
#define DEBUGP_FMT(var, fmt)
#define DEBUGP_FMT_LN(var, fmt)
//#define DEBUG_PRINTF(...)
#endif

#ifdef DEBUG_VERSION
// LOGP is switched on for debug version
#define ASSERT(x, n)   { if (!(x)) maik.err->fatal(n); }
#define LOGP(txt)  Serial.print(F(txt))
#define LOGP_LN(txt)  Serial.println(F(txt))
#define LOGP_VAR(var)  Serial.print(var)
#define LOGP_VAR_LN(var)  Serial.println(var)
#define LOGP_FMT(var, fmt)  Serial.print(var, fmt)
#define LOGP_FMT_LN(var, fmt)  Serial.println(var, fmt)
//#define LOG_PRINTF(...)  Serial.printf(__VA_ARGS__)
#else
// LOGP is switched off for release version
#define ASSERT(x, n)
#define LOGP(txt)
#define LOGP_LN(txt)
#define LOGP_VAR(var)
#define LOGP_VAR_LN(var)
#define LOGP_FMT(var, fmt)
#define LOGP_FMT_LN(var, fmt)
//#define LOG_PRINTF(...)
#endif

#define PRINT(txt)  print(F(txt))
#define PRINT_LN(txt)  println(F(txt))
#define PRINT_VAR(var)  print(var)
#define PRINT_VAR_LN(var)  println(var)
#define PRINT_FMT(var, fmt)  print(var, fmt)
#define PRINT_FMT_LN(var, fmt)  println(var, fmt)
#define PRINTF(...)  printf(__VA_ARGS__)

#endif
