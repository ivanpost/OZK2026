#include "Command.h"

namespace {
bool space(char c) { return c == ' ' || c == '\t'; }
char upper(char c) { return c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c; }
}

bool parseCommand(const char* p, Command& command) {
    while (space(*p)) ++p;
    const char code = upper(*p++);
    if (code == '?') {
        if (upper(*p) == 'S') ++p;
        while (space(*p)) ++p;
        if (*p) return false;
        command = {'?', 0}; return true;
    }
    if (code < 'A' || code > 'Z') return false;
    bool negative = false;
    if (*p == '-' || *p == '+') negative = *p++ == '-';
    if (*p < '0' || *p > '9') return false;
    uint32_t magnitude = 0;
    while (*p >= '0' && *p <= '9') {
        magnitude = magnitude * 10UL + (*p++ - '0');
        if (magnitude > 32768UL) return false;
    }
    const bool angle = code == 'U' || code == 'D';
    if (angle) {
        magnitude *= 10UL;
        if (*p == '.') {
            ++p;
            if (*p < '0' || *p > '9') return false;
            magnitude += *p++ - '0';
        }
    }
    while (space(*p)) ++p;
    if (*p || magnitude > (negative ? 32768UL : 32767UL)) return false;
    const int32_t signedValue = negative ? -static_cast<int32_t>(magnitude) : static_cast<int32_t>(magnitude);
    command = {code, static_cast<int16_t>(signedValue)};
    return true;
}
