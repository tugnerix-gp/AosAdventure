/*
AFAIK the stack is 4 KB in size for ESP8266.
This API system_get_free_heap_size() is useful to get the free heap.
And this API system_print_meminfo() is informative in terms of data, rodata, bss, and heap.
There is no stack API!
*/


#include "ControlPanel.h"

ControlPanel panel;

void
ControlPanel::setup()
{
    pinMode(run_LED, OUTPUT);
    led_state = 1;
    digitalWrite(run_LED, led_state);
}

void ControlPanel::run()
{
        // if the LED is off turn it on and vice-versa:
        if (led_state == 0) {
            led_state = 1;
        } else {
            led_state = 0;
        }

        // set the LED with the ledState of the variable:
        digitalWrite(run_LED, led_state);
}

// gibt den freien Speicherbereich zwischen Stack und Heap zurück!
uint32_t ControlPanel::stackSize()
{
    char stack;
    uint32_t s = (uint32_t)stack_start - (uint32_t)&stack;
    if (s > max_stack) max_stack = s;
    return max_stack;
}

void ControlPanel::stackStart(char *start)
{
    stack_start = start;
}

uint32_t ControlPanel::freeHeapSize()
{
    return ESP.getFreeHeap(); //system_get_free_heap_size();
}
