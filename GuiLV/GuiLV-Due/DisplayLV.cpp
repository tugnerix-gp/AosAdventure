#define DEBUG

/*Using LVGL with Arduino requires some extra steps:
 *Be sure to read the docs here: https://docs.lvgl.io/master/integration/framework/arduino.html  */

#include "DisplayLV.h"
#include "Screen_home.h"

#if LV_USE_TFT_ESPI
#include <TFT_eSPI.h>
#endif

/*To use the built-in examples and demos of LVGL uncomment the includes below respectively.
 *You also need to copy `lvgl/examples` to `lvgl/src/examples`. Similarly for the demos `lvgl/demos` to `lvgl/src/demos`.
 *Note that the `lv_examples` library is for LVGL v7 and you shouldn't install it for this version (since LVGL v8)
 *as the examples and demos are now part of the main LVGL library. */

//#include <examples/lv_examples.h>
//#include <demos/lv_demos.h>

/*Set to your screen resolution and rotation*/
#define TFT_HOR_RES   320
#define TFT_VER_RES   480

#ifdef LANDSCAPE
#ifdef REVERSE
#define TFT_ROTATION  LV_DISPLAY_ROTATION_3
#else
#define TFT_ROTATION  LV_DISPLAY_ROTATION_1
#endif
#else
#ifdef REVERSE
#define TFT_ROTATION  LV_DISPLAY_ROTATION_2
#else
#define TFT_ROTATION  LV_DISPLAY_ROTATION_0
#endif
#endif


/*LVGL draw into this buffer, 1/10 screen size usually works well. The size is in bytes*/
#define DRAW_BUF_SIZE (TFT_HOR_RES * TFT_VER_RES / 10 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

DisplayLV display;

#ifdef LIB_ADAFRUIT_TFTLCD
//Adafruit_TFTLCD tft(LCD_CS, LCD_CD, LCD_WR, LCD_RD, LCD_RESET);
// If using the shield, all control and data lines are fixed, and
// a simpler declaration can optionally be used:
static Adafruit_TFTLCD tft;
#endif

#ifdef LIB_MCUFRIEND_KBV
static MCUFRIEND_kbv tft;
#endif

// For better pressure precision, we need to know the resistance
// between X+ and X- Use any multimeter to read it
// For the one we're using, its 300 ohms across the X plate
static TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

static unsigned int display_size_x;
static unsigned int display_size_y;
static unsigned int touch_pos_x;
static unsigned int touch_pos_y;
static unsigned int touch_max_x = (TS_MAX_X-TS_MIN_X);
static unsigned int touch_max_y = (TS_MAX_Y-TS_MIN_Y);
static TSPoint p;
//static bool pressed = false;
//static uint8_t threshhold = 0;


#if LV_USE_LOG != 0
void my_print( lv_log_level_t level, const char * buf )
{
    LV_UNUSED(level);
    Serial.println(buf);
    Serial.flush();
}
#endif

/* LVGL calls it when a rendered image needs to copied to the display*/
void my_disp_flush( lv_display_t *disp, const lv_area_t *area, uint8_t * px_map)
{
    /*Copy `px map` to the `area`*/

    /*For example ("my_..." functions needs to be implemented by you)
    uint32_t w = lv_area_get_width(area);
    uint32_t h = lv_area_get_height(area);

    my_set_window(area->x1, area->y1, w, h);
    my_draw_bitmaps(px_map, w * h);
     */

    int16_t x = area->x1;
    int16_t y = area->y1;
    
    int16_t w = lv_area_get_width(area);
    int16_t h = lv_area_get_height(area);

    // AdafruitGFX Funktion to draw Bitmap
    // void drawRGBBitmap(int16_t x, int16_t y, uint16_t *bitmap, int16_t w, int16_t h);
    tft.drawRGBBitmap(x, y, (uint16_t*)px_map, w, h);
    
    /*Call it to tell LVGL you are ready*/
    lv_display_flush_ready(disp);
}

/*Read the touchpad*/
void my_touchpad_read( lv_indev_t * indev, lv_indev_data_t * data )
{
    /*For example  ("my_..." functions needs to be implemented by you)
    int32_t x, y;
    bool touched = my_get_touch( &x, &y );

    if(!touched) {
        data->state = LV_INDEV_STATE_RELEASED;
    } else {
        data->state = LV_INDEV_STATE_PRESSED;

        data->point.x = x;
        data->point.y = y;
    }
     */
    p = ts.getPoint();

    // if sharing pins, you'll need to fix the directions of the touchscreen pins
    //pinMode(XP, OUTPUT);
    pinMode(XM, OUTPUT);
    pinMode(YP, OUTPUT);
    //pinMode(YM, OUTPUT);  

    // we have some minimum pressure we consider 'valid'
    // pressure of 0 means no pressing!
    if (p.z > ts.pressureThreshhold) {
        int val_x = p.x - TS_MIN_X;
        int val_y = p.y - TS_MIN_Y;
        if (val_x < 0) val_x = 0;
        if (val_y < 0) val_y = 0;
        touch_pos_x = display_size_x * val_x / touch_max_x;
        touch_pos_y = display_size_y * val_y / touch_max_y;
#ifdef TOUCH_SCREEN_REVERSE_X
        if (display_size_x > touch_pos_x)
            touch_pos_x = display_size_x - touch_pos_x;
        else
            touch_pos_x = 0;
#endif
#ifdef TOUCH_SCREEN_REVERSE_Y
        if (display_size_y > touch_pos_y)
            touch_pos_y = display_size_y - touch_pos_y;
        else
            touch_pos_y = 0;
#endif            
        DEBUGP("Pressed: ");
        DEBUGP_VAR(touch_pos_x);
        DEBUGP("x");
        DEBUGP_VAR_LN(touch_pos_y);
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = touch_pos_x;
        data->point.y = touch_pos_y;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
        data->point.x = touch_pos_x;
        data->point.y = touch_pos_y;
    }
}

/*use Arduinos millis() as tick source*/
static uint32_t my_tick(void)
{
    return millis();
}




void DisplayLV::setup()
{
/**** Initialize TFT ****/
    
    pinMode(XM, OUTPUT);
    pinMode(YP, OUTPUT);

    tft.reset();

    uint16_t identifier = tft.readID();
    LOGP("LCD driver chip id: ");
    LOGP_FMT_LN(identifier, HEX);

    if(identifier == 0x9341) {
        LOGP_LN("ILI 9341 LCD driver");
    } else if(identifier == 0x9486) {
        LOGP_LN("ILI 9486 LCD driver");
    } else {
        LOGP("Unknown LCD driver!");
        return;
    }

    tft.begin(identifier);

    LOGP("TFT size: ");
    LOGP_VAR(tft.width());
    LOGP("x");
    LOGP_VAR_LN(tft.height());

#ifdef LANDSCAPE
    DEBUGP_LN("Landscape");
    display_size_x = tft.height();
    display_size_y = tft.width();
#else
    DEBUGP_LN("Portrait");
    display_size_x = tft.width();
    display_size_y = tft.height();
#endif

    tft.setRotation(TFT_ROTATION); // 0 - 3

    tft.fillScreen(BLACK);


/**** Initialize LVGL ****/
    
    String LVGL_Arduino = "LVGL: ";
    LVGL_Arduino += String('V') + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();

    DEBUGP_VAR_LN( LVGL_Arduino );

    lv_init();

    /*Set a tick source so that LVGL will know how much time elapsed. */
    lv_tick_set_cb(my_tick);

    /* register print function for debugging */
#if LV_USE_LOG != 0
    lv_log_register_print_cb( my_print );
#endif

    lv_display_t * disp;
#if LV_USE_TFT_ESPI
    /*TFT_eSPI can be enabled lv_conf.h to initialize the display in a simple way*/
    disp = lv_tft_espi_create(TFT_HOR_RES, TFT_VER_RES, draw_buf, sizeof(draw_buf));
    lv_display_set_rotation(disp, TFT_ROTATION);

#else
    /*Else create a display yourself*/
    disp = lv_display_create(TFT_HOR_RES, TFT_VER_RES);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, draw_buf, NULL, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
#endif

    /*Initialize the (dummy) input device driver*/
    lv_indev_t * indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER); /*Touchpad should have POINTER type*/
    lv_indev_set_read_cb(indev, my_touchpad_read);




/**** Create GUI ****/
    screen_home.draw();
}

void DisplayLV::run()
{
    /* let the GUI do its work */
    lv_timer_handler();
    screen_home.loop();
}
