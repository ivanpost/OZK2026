#pragma once
#include <stdint.h>
class Servo {
public:
    bool attached_ = false;
    int value = 0, writes = 0;
    uint8_t pin = 255;
    uint8_t attach(uint8_t p, int = 544, int = 2400) { pin = p; attached_ = true; return 1; }
    void write(int v) { value = v; ++writes; }
    void writeMicroseconds(int v) { value = v; ++writes; }
    bool attached() const { return attached_; }
};
