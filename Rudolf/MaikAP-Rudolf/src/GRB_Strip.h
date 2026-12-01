#ifndef GRB_STRIP_H_
#define GRB_STRIP_H_

#include "GRB_Settings.h"
#include "MaikAP-Rudolf.h"

class GRB_Strip : public GRB_Settings
{
  private:
    unsigned long previousMillis = 0;
    unsigned long anim_rand_previousMillis = 0;
    unsigned long interval;

  public:
  
    void setup(GRB_Strip *g, uint8_t pin_red, uint8_t pin_green, uint8_t pin_blue);
    void loop();

    enum GRB_ANIM anim_get();
    void anim_color_blink_on();
    void anim_color_cycle_on();
    void anim_color_rand_on();
    void anim_off();
    void set_interval(long interval);
    long get_interval();
    void set_step(uint8_t step);
    uint8_t get_step();
    void set_on_mask(uint8_t mask);
    uint8_t get_on_mask();
    void set_off_mask(uint8_t mask);
    uint8_t get_off_mask();
    void start_anim();

};


#endif
