#include <DFRobot_GDL.h>
#include <DFRobot_GDL_StaticMock.h>

using namespace mocks;

DFRobot_ST7735_80x160_HW_SPI::DFRobot_ST7735_80x160_HW_SPI(uint8_t dc, uint8_t cs, uint8_t rst)
    : dc{dc}
    , cs{cs}
    , rst{rst}
{}

void DFRobot_ST7735_80x160_HW_SPI::begin() {
    DFRobot_GDL_StaticMock::get().begin();
}

void DFRobot_ST7735_80x160_HW_SPI::setTextSize(uint8_t s) {
    DFRobot_GDL_StaticMock::get().setTextSize(s);
}

void DFRobot_ST7735_80x160_HW_SPI::setTextColor(uint16_t c) {
    DFRobot_GDL_StaticMock::get().setTextColor(c);
}

void DFRobot_ST7735_80x160_HW_SPI::fillScreen(uint16_t color) {
    DFRobot_GDL_StaticMock::get().fillScreen(color);
}

void DFRobot_ST7735_80x160_HW_SPI::setFont(const GFXfont *f) {
    DFRobot_GDL_StaticMock::get().setFont(f);
}

void DFRobot_ST7735_80x160_HW_SPI::setCursor(int16_t x, int16_t y) {
    DFRobot_GDL_StaticMock::get().setCursor(x, y);
}

void DFRobot_ST7735_80x160_HW_SPI::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    DFRobot_GDL_StaticMock::get().fillRect(x, y, w, h, color);
}

void DFRobot_ST7735_80x160_HW_SPI::print(const char* text) {
    DFRobot_GDL_StaticMock::get().print(text);
}

uint8_t DFRobot_ST7735_80x160_HW_SPI::getDc() const {
    return dc;
}

uint8_t DFRobot_ST7735_80x160_HW_SPI::getCs() const {
    return cs;
}

uint8_t DFRobot_ST7735_80x160_HW_SPI::getRst() const {
    return rst;
}