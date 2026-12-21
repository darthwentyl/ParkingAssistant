#include <src/tasks/screen/ScreenTextController.h>

#include <SemaphoreHandleStaticMock.h>
#include <DefaultTestSetUp.h>
#include <QueueHandleStaticMock.h>
#include <DFRobot_GDL_StaticMock.h>

namespace {

using namespace testing;
using namespace mw::tasks;
using namespace mw::messages;
using namespace mocks;

class ScreenTextController_tests : public DefaultTestSetUp {
public:
    ~ScreenTextController_tests() = default;
};

TEST_F(ScreenTextController_tests, listen_receive_screen_text_msg) {
    auto& queueMock = QueueHandleStaticMock::get();
    auto& gdlMock = DFRobot_GDL_StaticMock::get();

    constexpr char text[] = "Hello";
    constexpr uint8_t line = 0;
    constexpr uint16_t color = COLOR_RGB565_SKYBLUE;

    AnyMessage msg;
    msg.screenText = ScreenTextMsg{};
    msg.screenText.color = color;
    msg.screenText.line = line;
    msg.screenText.setText(text);

    EXPECT_CALL(queueMock, xQueueReceive(Eq(this), _, Eq(portMAX_DELAY))).WillOnce(Invoke(
        [&msg](auto, void* buffer, auto) {
            *static_cast<AnyMessage*>(buffer) = msg;
            return pdTRUE;
        }
    ));

    EXPECT_CALL(gdlMock, begin()).Times(1);
    EXPECT_CALL(gdlMock, setTextSize(_)).Times(1);
    EXPECT_CALL(gdlMock, fillScreen(_)).Times(1);
    EXPECT_CALL(gdlMock, setFont(_)).Times(1);
    EXPECT_CALL(gdlMock, setCursor(Eq(0), Eq(19))).Times(1);
    EXPECT_CALL(gdlMock, fillRect(Eq(0), Eq(5), Eq(160), Eq(19), Eq(COLOR_RGB565_BLACK))).Times(1);
    EXPECT_CALL(gdlMock, setTextColor(Eq(color))).Times(1);
    EXPECT_CALL(gdlMock, print(StrEq(text))).Times(1);

    ScreenTextController controller{this};
    controller.listen();
}

TEST_F(ScreenTextController_tests, listen_empty_message) {
    auto& queueMock = QueueHandleStaticMock::get();
    auto& gdlMock = DFRobot_GDL_StaticMock::get();

    AnyMessage msg;
    msg.header.id = MsgId::EMPTY;

    EXPECT_CALL(queueMock, xQueueReceive(Eq(this), _, Eq(portMAX_DELAY))).WillOnce(Invoke(
        [&msg](auto, void* buffer, auto) {
            *static_cast<AnyMessage*>(buffer) = msg;
            return pdTRUE;
        }
    ));

    EXPECT_CALL(gdlMock, begin()).Times(1);
    EXPECT_CALL(gdlMock, setTextSize(_)).Times(1);
    EXPECT_CALL(gdlMock, fillScreen(_)).Times(1);
    EXPECT_CALL(gdlMock, setFont(_)).Times(1);
    EXPECT_CALL(gdlMock, setCursor(_, _)).Times(0);
    EXPECT_CALL(gdlMock, fillRect(_, _, _, _, _)).Times(0);
    EXPECT_CALL(gdlMock, setTextColor(_)).Times(0);
    EXPECT_CALL(gdlMock, print(_)).Times(0);

    ScreenTextController controller{this};
    controller.listen();
}

} // anonymous