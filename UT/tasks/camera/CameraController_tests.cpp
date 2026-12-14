#include <src/tasks/camera/CameraController.h>
#include <src/tasks/TasksManager.h>

#include <DefaultTestSetUp.h>
#include <WiFiStaticMock.h>
#include <DFRobot_AXP313A_StaticMock.h>
#include <EspCameraStaticMock.h>
#include <StdLibStaticMock.h>
#include <QueueHandleStaticMock.h>

namespace {

using namespace testing;
using namespace mw::tasks;
using namespace mocks;

constexpr int32_t CAM_OK = 0;
constexpr int32_t CAM_NOK = -1;
constexpr int32_t SUCCESS = 0;

class CameraController_tests : public DefaultTestSetUp {
public:
    ~CameraController_tests() = default;

protected:
    void SetUp() override {
        DefaultTestSetUp::SetUp();

        tasksManager.registerAddress(ETaskId::SCREEN_TEXT, &screenAddr);

        auto& stdLib = StdLibStaticMock::get();
        EXPECT_CALL(stdLib, close(_)).Times(AnyNumber());
    }

    int32_t screenAddr = 0xdeadbeef;
    TasksManager tasksManager;
};

TEST_F(CameraController_tests, begin_success) {
    auto& stdLib = StdLibStaticMock::get();
    auto& wifi = WiFiStaticMock::get();
    auto& axp = DFRobot_AXP313A_StaticMock::get();
    auto& espCam = EspCameraStaticMock::get();
    sensor_t camSensor{};

    constexpr int32_t sockFd = 1234;

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));
    EXPECT_CALL(axp, begin()).WillOnce(Return(CAM_OK));
    EXPECT_CALL(axp, enableCameraPower(Eq(DFRobot_AXP313A::eOV2640))).Times(1);
    EXPECT_CALL(espCam, esp_camera_init(_)).WillOnce(Return(ESP_OK));
    EXPECT_CALL(espCam, esp_camera_sensor_get()).WillOnce(Return(&camSensor));
    EXPECT_CALL(camSensor, set_brightness(_, _)).Times(1);
    EXPECT_CALL(camSensor, set_contrast(_, _)).Times(1);
    EXPECT_CALL(camSensor, set_saturation(_, _)).Times(1);

    CameraController controller{tasksManager};
    EXPECT_TRUE(controller.begin());
}

TEST_F(CameraController_tests, begin_camera_failed) {
    auto& axp = DFRobot_AXP313A_StaticMock::get();

    EXPECT_CALL(axp, begin()).WillRepeatedly(Return(CAM_NOK));

    CameraController controller{tasksManager};
    EXPECT_FALSE(controller.begin());
}

TEST_F(CameraController_tests, begin_wifi_failed) {
    auto& wifi = WiFiStaticMock::get();
    auto& axp = DFRobot_AXP313A_StaticMock::get();
    auto& espCam = EspCameraStaticMock::get();
    sensor_t camSensor{};

    EXPECT_CALL(axp, begin()).WillOnce(Return(CAM_OK));
    EXPECT_CALL(axp, enableCameraPower(Eq(DFRobot_AXP313A::eOV2640))).Times(1);
    EXPECT_CALL(espCam, esp_camera_init(_)).WillOnce(Return(ESP_OK));
    EXPECT_CALL(espCam, esp_camera_sensor_get()).WillOnce(Return(&camSensor));
    EXPECT_CALL(camSensor, set_brightness(_, _)).Times(1);
    EXPECT_CALL(camSensor, set_contrast(_, _)).Times(1);
    EXPECT_CALL(camSensor, set_saturation(_, _)).Times(1);
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(false));

    CameraController controller{tasksManager};
    EXPECT_FALSE(controller.begin());
}

TEST_F(CameraController_tests, stream_success) {
    auto& stdLib = StdLibStaticMock::get();
    auto& queueMock = QueueHandleStaticMock::get();
    auto& espCamera = EspCameraStaticMock::get();

    const int32_t clientAddr = 1234;
    std::array<uint8_t, 2> buff;

    camera_fb_t frame;
    frame.buf = buff.data();
    frame.len = buff.size();

    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientAddr));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, send(_, _, _, _))
        .WillOnce(Return(SUCCESS))
        .WillOnce(Return(SUCCESS))
        .WillOnce(Return(-1));
    EXPECT_CALL(queueMock, xQueueSend(_, _, _)).WillRepeatedly(Return(pdPASS));
    EXPECT_CALL(espCamera, esp_camera_fb_get()).WillRepeatedly(Return(&frame));
    EXPECT_CALL(espCamera, esp_camera_fb_return(Eq(&frame))).Times(2);

    CameraController controller{tasksManager};
    controller.stream();
}

TEST_F(CameraController_tests, stream_second_send_disconnect) {
    auto& stdLib = StdLibStaticMock::get();
    auto& queueMock = QueueHandleStaticMock::get();
    auto& espCamera = EspCameraStaticMock::get();

    const int32_t clientAddr = 1234;
    std::array<uint8_t, 2> buff;

    camera_fb_t frame;
    frame.buf = buff.data();
    frame.len = buff.size();

    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientAddr));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, send(_, _, _, _))
        .WillOnce(Return(SUCCESS))
        .WillOnce(Return(-1));
    EXPECT_CALL(queueMock, xQueueSend(_, _, _)).WillRepeatedly(Return(pdPASS));
    EXPECT_CALL(espCamera, esp_camera_fb_get()).WillRepeatedly(Return(&frame));
    EXPECT_CALL(espCamera, esp_camera_fb_return(Eq(&frame))).Times(1);

    CameraController controller{tasksManager};
    controller.stream();
}

TEST_F(CameraController_tests, stream_accept_failed) {
    auto& stdLib = StdLibStaticMock::get();
    auto& queueMock = QueueHandleStaticMock::get();

    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(queueMock, xQueueSend(_, _, _)).WillRepeatedly(Return(pdPASS));

    CameraController controller{tasksManager};
    controller.stream();
}

TEST_F(CameraController_tests, stream_sendStatus_to_nullptr) {
    auto& stdLib = StdLibStaticMock::get();
    auto& queueMock = QueueHandleStaticMock::get();

    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(queueMock, xQueueSend(_, _, _)).Times(0);

    TasksManager emptyTasksManager{};

    CameraController controller{emptyTasksManager};
    controller.stream();
}

} // anonymous