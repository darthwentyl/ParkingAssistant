#include <esp_camera.h>
#include <mocks/EspCameraStaticMock.h>

using namespace mocks;

bool psramFound() {
    return EspCameraStaticMock::get().psramFound();
}

esp_err_t esp_camera_init(const camera_config_t* config) {
    return EspCameraStaticMock::get().esp_camera_init(config);
}

sensor_t* esp_camera_sensor_get() {
    return EspCameraStaticMock::get().esp_camera_sensor_get();
}

camera_fb_t* esp_camera_fb_get() {
    return EspCameraStaticMock::get().esp_camera_fb_get();
}

void esp_camera_fb_return(camera_fb_t * fb) {
    return EspCameraStaticMock::get().esp_camera_fb_return(fb);
}