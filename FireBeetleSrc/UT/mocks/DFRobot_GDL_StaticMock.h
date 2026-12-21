#include <gmock/gmock.h>
#include <gfxfont.h>

namespace mocks {

class DFRobot_GDL_StaticMock {
public:
    DFRobot_GDL_StaticMock(const DFRobot_GDL_StaticMock&) = delete;
    DFRobot_GDL_StaticMock& operator = (const DFRobot_GDL_StaticMock&) = delete;
    DFRobot_GDL_StaticMock(DFRobot_GDL_StaticMock&&) = delete;
    DFRobot_GDL_StaticMock& operator = (DFRobot_GDL_StaticMock&&) = delete;
    ~DFRobot_GDL_StaticMock() = default;

    static testing::StrictMock<DFRobot_GDL_StaticMock>& get();

    MOCK_METHOD(void, begin, (), ());
    MOCK_METHOD(void, setTextSize, (uint8_t), ());
    MOCK_METHOD(void, setTextColor, (uint16_t), ());
    MOCK_METHOD(void, fillScreen, (uint16_t), ());
    MOCK_METHOD(void, setFont, (const GFXfont*), ());
    MOCK_METHOD(void, setCursor, (int16_t, int16_t), ());
    MOCK_METHOD(void, fillRect, (int16_t, int16_t, int16_t, int16_t, uint16_t), ());
    MOCK_METHOD(void, print, (const char*), ());

private:
    friend class testing::StrictMock<DFRobot_GDL_StaticMock>;
    DFRobot_GDL_StaticMock() = default;
};

} // mocks