#ifndef MOS_DISPLAY_OPTIONS_H_
#define MOS_DISPLAY_OPTIONS_H_

#include "Options.h"
#include "MOS_Boards.h"


#if 0   
// Use individual settings
// =======================

// Display
// -------

/* Select LANDSCAPE or PORTRAIT
 */
//#define LANDSCAPE

/* Select reverse Orientation
 */
//#define REVERSE


// Touchscreen
// -----------

/* Select Touchscreen
 */
//#define TOUCH_SCREEN_28_TFTLCD_ELEGOO_HSD028309
//#define TOUCH_SCREEN_35_TFTLCD_HSD035577A7
//#define TOUCH_SCREEN_35_TFTLCD_EM3637_01

/* Change when Touchscreen X axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_X

/* Change when Touchscreen Y axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_Y


#else

// Use Settings depending on the Application
// =========================================

#ifdef APP_DEFAULT
#ifdef MOS_AVR
#if defined ARDUINO_AVR_UNO
// Gui-Uno
// =======

// Display
// -------

/* Select LANDSCAPE or PORTRAIT
 */
//#define LANDSCAPE

/* Select reverse Orientation
 */
//#define REVERSE


// Touchscreen
// -----------

/* Select Touchscreen
 */
#define TOUCH_SCREEN_28_TFTLCD_ELEGOO_HSD028309

/* Change when Touchscreen X axle is reverse to display
 */
#define TOUCH_SCREEN_REVERSE_X

/* Change when Touchscreen Y axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_Y

#elif defined ARDUINO_AVR_MEGA2560

// Gui-Mega
// ========

// Display
// -------

/* Select LANDSCAPE or PORTRAIT
 */
//#define LANDSCAPE

/* Select reverse Orientation
 */
#define REVERSE


// Touchscreen
// -----------

/* Select Touchscreen
 */
#define TOUCH_SCREEN_35_TFTLCD_EM3637_01

/* Change when Touchscreen X axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_X

/* Change when Touchscreen Y axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_Y

#endif // Arduino-Mega2560

#elif defined MOS_ARM
// Gui-Due + GuiLV-Due
// ===================

// Display
// -------

/* Select LANDSCAPE or PORTRAIT
 */
//#define LANDSCAPE

/* Select reverse Orientation
 */
//#define REVERSE


// Touchscreen
// -----------

/* Select Touchscreen
 */
#define TOUCH_SCREEN_35_TFTLCD_HSD035577A7

/* Change when Touchscreen X axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_X

/* Change when Touchscreen Y axle is reverse to display
 */
#define TOUCH_SCREEN_REVERSE_Y


#elif defined MOS_R4
// Gui-R4
// ======

// Display
// -------

/* Select LANDSCAPE or PORTRAIT
 */
//#define LANDSCAPE

/* Select reverse Orientation
 */
//#define REVERSE


// Touchscreen
// -----------

/* Select Touchscreen
 */
#define TOUCH_SCREEN_28_TFTLCD_ELEGOO_HSD028309

/* Change when Touchscreen X axle is reverse to display
 */
#define TOUCH_SCREEN_REVERSE_X

/* Change when Touchscreen Y axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_Y

#endif //APP_DEFAULT


#elif defined  APP_RANT
// ====================

// Display
// -------

/* Select LANDSCAPE or PORTRAIT
 */
//#define LANDSCAPE

/* Select reverse Orientation
 */
#define REVERSE


// Touchscreen
// -----------

/* Select Touchscreen
 */
#define TOUCH_SCREEN_35_TFTLCD_EM3637_01

/* Change when Touchscreen X axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_X

/* Change when Touchscreen Y axle is reverse to display
 */
//#define TOUCH_SCREEN_REVERSE_Y


#elif defined APP_JAMES
//=====================

#endif  // Application

#endif  // individual or application settings
#endif  // DISPLAY_OPTIONS_H_
