#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <avr/pgmspace.h>
class __FlashStringHelper;
#define F(text) (reinterpret_cast<const __FlashStringHelper*>(PSTR(text)))
#define OUTPUT 1
extern uint32_t fakeNow;
extern uint8_t fakePins[32];
extern int fakePwm[32];
inline uint32_t millis() { return fakeNow; }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t p, uint8_t v) { fakePins[p] = v; }
inline void analogWrite(uint8_t p, int v) { fakePwm[p] = v; }

class FakeSerial {
public:
    uint32_t baud = 0;
    char output[1024] = {};
    uint16_t length = 0;
    bool writable = true;
    void begin(uint32_t value) { baud = value; }
    int available() const { return head != tail; }
    int availableForWrite() const { return writable ? 64 : 0; }
    int read() { uint8_t c = input[tail]; tail = (tail + 1) % 128; return c; }
    void feed(char c) { input[head] = c; head = (head + 1) % 128; }
    void feed(const char* p) { while (*p) feed(*p++); }
    void clearOutput() { length = 0; output[0] = 0; }
    void write(uint8_t c) {
        if (length < sizeof(output) - 1) { output[length++] = c; output[length] = 0; }
    }
private:
    char input[128] = {};
    uint8_t head = 0, tail = 0;
};
extern FakeSerial Serial1;
