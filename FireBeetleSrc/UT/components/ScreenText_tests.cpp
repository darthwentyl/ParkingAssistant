#include <gtest/gtest.h>
#include <src/components/ScreenText.h>
#include <DFRobot_GDL_StaticMock.h>

namespace {

using namespace testing;
using namespace mw::components;
using namespace mocks;

class ScreenText_tests : public Test {
public:
    ~ScreenText_tests() = default;
};

TEST_F(ScreenText_tests, display) {
    auto& gdlMock = DFRobot_GDL_StaticMock::get();

    constexpr char msg[] = "Hello";
    constexpr uint8_t line = 2;
    constexpr uint16_t color = COLOR_RGB565_GREEN;

    EXPECT_CALL(gdlMock, begin()).Times(1);
    EXPECT_CALL(gdlMock, setTextSize(Eq(1))).Times(1);
    EXPECT_CALL(gdlMock, fillScreen(Eq(COLOR_RGB565_BLACK))).Times(1);
    EXPECT_CALL(gdlMock, setFont(Eq(&FreeMono12pt7b))).Times(1);
    EXPECT_CALL(gdlMock, setCursor(Eq(0), Eq(57))).Times(1);
    EXPECT_CALL(gdlMock, fillRect(Eq(0), Eq(43), Eq(160), Eq(19), Eq(COLOR_RGB565_BLACK))).Times(1);
    EXPECT_CALL(gdlMock, setTextColor(Eq(color))).Times(1);
    EXPECT_CALL(gdlMock, print(StrEq(msg))).Times(1);

    ScreenText screenText{};
    screenText.display(msg, line, color);
}

} // anonymous