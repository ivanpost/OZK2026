#pragma once
#include <stdint.h>
extern int32_t fakeTicks;
class Encoder {
public:
    Encoder(uint8_t, uint8_t) {}
    int32_t read() const { return fakeTicks; }
};
