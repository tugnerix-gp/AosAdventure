#pragma once
#include <Arduino.h>

class TelnetFilterStream : public Stream {
    Stream& base;
    uint8_t state = 0;
    uint8_t cmd = 0;

    int filterNext(bool consume) {
        while (base.available()) {
            int c = base.peek();
            if (state == 0) {
                if (c == 0xFF) { base.read(); state = 1; continue; }
                return consume ? base.read() : c;
            } else if (state == 1) {
                cmd = base.read();
                state = (cmd >= 0xFB && cmd <= 0xFE) ? 2 : 0;
            } else if (state == 2) {
                uint8_t opt = base.read();
                state = 0;
                if (cmd == 0xFD) { uint8_t r[3] = {0xFF, 0xFC, opt}; base.write(r, 3); }
                else if (cmd == 0xFB) { uint8_t r[3] = {0xFF, 0xFE, opt}; base.write(r, 3); }
            }
        }
        return -1;
    }

public:
    TelnetFilterStream(Stream& s) : base(s) {}
    void reset() { state = 0; }
    int available() override { return filterNext(false) != -1 ? 1 : 0; }
    int read() override { return filterNext(true); }
    int peek() override { return filterNext(false); }
    size_t write(uint8_t b) override { return base.write(b); }
    size_t write(const uint8_t* buf, size_t size) override { return base.write(buf, size); }
    void flush() override { base.flush(); }
};
