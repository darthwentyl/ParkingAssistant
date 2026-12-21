#include <gmock/gmock.h>

#include <esp_err.h>
#include <esp_camera.h>

namespace mocks {

class EspCameraStaticMock {
public:
    EspCameraStaticMock(const EspCameraStaticMock&) = delete;
    EspCameraStaticMock& operator = (const EspCameraStaticMock&) = delete;
    EspCameraStaticMock(EspCameraStaticMock&&) = delete;
    EspCameraStaticMock& operator = (EspCameraStaticMock&&) = delete;
    ~EspCameraStaticMock() = default;

    static testing::StrictMock<EspCameraStaticMock>& get();

    MOCK_METHOD(bool, psramFound, (), ());
    MOCK_METHOD(esp_err_t, esp_camera_init, (const camera_config_t*), ());
    MOCK_METHOD(sensor_t*, esp_camera_sensor_get, (), ());
    MOCK_METHOD(camera_fb_t*, esp_camera_fb_get, (), ());
    MOCK_METHOD(void, esp_camera_fb_return, (camera_fb_t*), ());

private:
    friend class testing::StrictMock<EspCameraStaticMock>;
    EspCameraStaticMock();
};

} // mocks