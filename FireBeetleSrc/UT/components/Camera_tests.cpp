#include <src/components/Camera.h>
#include <DFRobot_AXP313A_StaticMock.h>
#include <SemaphoreHandleStaticMock.h>
#include <EspCameraStaticMock.h>
#include <DefaultTestSetUp.h>

namespace {

using namespace testing;
using namespace mw::components;
using namespace mocks;

constexpr int32_t CAM_OK = 0;
constexpr int32_t CAM_NOK = -1;

class Camera_tests : public DefaultTestSetUp {
public:
    ~Camera_tests() = default;
};

TEST_F(Camera_tests, init_success) {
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

    Camera camera{};
    EXPECT_TRUE(camera.init());
}

TEST_F(Camera_tests, init_axp_failed) {
    auto& axp = DFRobot_AXP313A_StaticMock::get();

    EXPECT_CALL(axp, begin()).WillRepeatedly(Return(CAM_NOK));
    EXPECT_CALL(axp, enableCameraPower(_)).Times(0);

    Camera camera{};
    EXPECT_FALSE(camera.init());
}

TEST_F(Camera_tests, init_camera_failed) {
    auto& axp = DFRobot_AXP313A_StaticMock::get();
    auto& espCam = EspCameraStaticMock::get();

    EXPECT_CALL(axp, begin()).WillRepeatedly(Return(CAM_OK));
    EXPECT_CALL(axp, enableCameraPower(_)).Times(1);
    EXPECT_CALL(espCam, esp_camera_init(_)).WillOnce(Return(CAM_NOK));

    Camera camera{};
    EXPECT_FALSE(camera.init());
}

TEST_F(Camera_tests, init_sensor_failed) {
    auto& axp = DFRobot_AXP313A_StaticMock::get();
    auto& espCam = EspCameraStaticMock::get();

    EXPECT_CALL(axp, begin()).WillRepeatedly(Return(CAM_OK));
    EXPECT_CALL(axp, enableCameraPower(_)).Times(1);
    EXPECT_CALL(espCam, esp_camera_init(_)).WillOnce(Return(ESP_OK));
    EXPECT_CALL(espCam, esp_camera_sensor_get()).WillOnce(Return(nullptr));

    Camera camera{};
    EXPECT_FALSE(camera.init());
}

TEST_F(Camera_tests, getFrame_success) {
    auto& espCam = EspCameraStaticMock::get();

    constexpr size_t len = 1;
    constexpr size_t width = 2;
    constexpr size_t height = 3;
    constexpr pixformat_t format = PIXFORMAT_RAW8;
    uint8_t buf[len] = {0};
    camera_fb_t frameBuffer{
        .buf = buf,
        .len = len,
        .width = width,
        .height = height,
        .format = format
    };

    EXPECT_CALL(espCam, esp_camera_fb_get()).WillOnce(Return(&frameBuffer));
    EXPECT_CALL(espCam, esp_camera_fb_return(Eq(&frameBuffer))).Times(1);

    Camera camera{};
    const camera_fb_t* retFrame = camera.getFrame();
    EXPECT_EQ(retFrame->buf, frameBuffer.buf);
    EXPECT_EQ(retFrame->len, frameBuffer.len);
    EXPECT_EQ(retFrame->width, frameBuffer.width);
    EXPECT_EQ(retFrame->height, frameBuffer.height);
    EXPECT_EQ(retFrame->format, frameBuffer.format);
}

TEST_F(Camera_tests, getFrame_not_last_released) {
    auto& espCam = EspCameraStaticMock::get();

    constexpr size_t len = 1;
    constexpr size_t width = 2;
    constexpr size_t height = 3;
    constexpr pixformat_t format = PIXFORMAT_RAW8;
    uint8_t buf[len] = {0};
    camera_fb_t frameBuffer {
        .buf = buf,
        .len = len,
        .width = width,
        .height = height,
        .format = format
    };

    EXPECT_CALL(espCam, esp_camera_fb_get())
        .WillOnce(Return(&frameBuffer));
    EXPECT_CALL(espCam, esp_camera_fb_return(Eq(&frameBuffer))).Times(1);

    Camera camera{};
    const camera_fb_t* retFrame = camera.getFrame();
    EXPECT_EQ(retFrame->buf, frameBuffer.buf);
    EXPECT_EQ(retFrame->len, frameBuffer.len);
    EXPECT_EQ(retFrame->width, frameBuffer.width);
    EXPECT_EQ(retFrame->height, frameBuffer.height);
    EXPECT_EQ(retFrame->format, frameBuffer.format);

    retFrame = camera.getFrame();
    EXPECT_EQ(retFrame->buf, frameBuffer.buf);
    EXPECT_EQ(retFrame->len, frameBuffer.len);
    EXPECT_EQ(retFrame->width, frameBuffer.width);
    EXPECT_EQ(retFrame->height, frameBuffer.height);
    EXPECT_EQ(retFrame->format, frameBuffer.format);
}

TEST_F(Camera_tests, getFrame_nullptr) {
    auto& espCam = EspCameraStaticMock::get();

    EXPECT_CALL(espCam, esp_camera_fb_get()).WillOnce(Return(nullptr));

    Camera camera{};
    const camera_fb_t* retFrame = camera.getFrame();
    EXPECT_EQ(retFrame, nullptr);
}

} // namespace