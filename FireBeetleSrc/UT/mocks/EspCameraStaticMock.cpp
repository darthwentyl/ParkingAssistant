#include <EspCameraStaticMock.h>

namespace mocks {

using namespace testing;

StrictMock<EspCameraStaticMock>& EspCameraStaticMock::get() {
    static StrictMock<EspCameraStaticMock> instance;
    return instance;
}

EspCameraStaticMock::EspCameraStaticMock() {
    ON_CALL(*this, psramFound()).WillByDefault(Return(false));
    ON_CALL(*this, esp_camera_init(_)).WillByDefault(Return(ESP_FAIL));
    ON_CALL(*this, esp_camera_sensor_get()).WillByDefault(Return(nullptr));
    ON_CALL(*this, esp_camera_fb_get()).WillByDefault(Return(nullptr));
}

} // mocks