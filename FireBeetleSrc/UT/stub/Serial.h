#pragma once

#include <cstdint>

class SerialClass {
public:
    void begin(uint32_t baud);
    void println(const char* text);

    explicit operator bool() const;
};

extern SerialClass Serial;