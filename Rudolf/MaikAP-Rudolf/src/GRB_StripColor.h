#ifndef GRB_STRIP_COLOR_H_
#define GRB_STRIP_COLOR_H_

#include <Arduino.h>

class GRB_StripColor {
  private:

    uint8_t pin;
    uint8_t ist = 0;
    uint8_t soll = 0;

    bool has_been_written = false;
    bool callback_is_set = false;
    void (*callback)(void) = nullptr;

  public:

    void display(bool fade, uint8_t step);

    void check_callback();

    void setup(uint8_t pin);

    void set(uint8_t color);

    uint8_t get();

    void set_callback(void (*f)(void));
};


#endif
