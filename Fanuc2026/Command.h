#pragma once
#include <stdint.h>

// Тот же логический шаг пригодится для EEPROM: код + знаковый аргумент.
// Будущий формат записи — явно 3 байта, а не зависимость от sizeof структуры.
struct Command {
    char code;
    int16_t value; // U/D — десятые градуса, R/Z — мм, T — мс, P — шкала 0...180.
};

// Строго одна команда в строке. Ничего не выполняет и не меняет задание.
bool parseCommand(const char* line, Command& command);
