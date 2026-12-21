#pragma once

#include <cstdint>
#include <gfxfont.h>

constexpr uint8_t D2 = 2;
constexpr uint8_t D3 = 3;
constexpr uint8_t D6 = 6;

constexpr uint16_t COLOR_RGB565_BLACK = 0x0000;
constexpr uint16_t COLOR_RGB565_GREEN = 0x0400;
constexpr uint16_t COLOR_RGB565_SKYBLUE = 0x867d;


class DFRobot_ST7735_80x160_HW_SPI {
public:
    DFRobot_ST7735_80x160_HW_SPI(uint8_t dc, uint8_t cs, uint8_t rst);

    void begin();
    void setTextSize(uint8_t s);
    void setTextColor(uint16_t c);
    void fillScreen(uint16_t color);
    void setFont(const GFXfont *f = nullptr);
    void setCursor(int16_t x, int16_t y);
    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void print(const char* text);

    uint8_t getDc() const;
    uint8_t getCs() const;
    uint8_t getRst() const;

private:
    uint8_t dc;
    uint8_t cs;
    uint8_t rst;
};