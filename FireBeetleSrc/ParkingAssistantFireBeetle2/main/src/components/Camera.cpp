#include <Arduino.h>

#include "src/components/Camera.h"
#include "src/helpers/SerialLogger.h"

#include "src/externals/camera_index.h"
#include "src/externals/board_config.h"
#include "src/externals/camera_pins.h"

namespace mw { namespace components {

Camera::Camera()
    : frame{nullptr}
{}

Camera::~Camera() {
    releaseFrame();
}

bool Camera::init() {
    if (initAxp() && initCamera() && initSensor()) {
        return true;
    }

    return false;
}

const camera_fb_t* Camera::getFrame() {
    if (frame != nullptr) {
        DBG("Last frame doesn't released, return last frame");
        return frame;

    }
    frame = esp_camera_fb_get();
    if (frame == nullptr) {
        ERR("Cannot get frame buff");
    }

    return frame;
}

void Camera::releaseFrame() {
    if (frame == nullptr) {
        DBG("Frame has already released");
        return;
    }
    esp_camera_fb_return(frame);
    frame = nullptr;
}

bool Camera::initAxp() {
    const uint64_t start = millis();
    int32_t res = axp.begin();
    while (res != 0 && millis() - start < 2000) {
        delay(10);
        res = axp.begin();
    }

    if (res != 0) {
        ERR("axp init failed with res: 0x%x", res);
        return false;
    }
    axp.enableCameraPower(axp.eOV2640);

    return true;
}

bool Camera::initCamera() {
    camera_config_t config{};
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.frame_size = FRAMESIZE_XGA;
    config.pixel_format = PIXFORMAT_JPEG;
    config.grab_mode = CAMERA_GRAB_LATEST;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.jpeg_quality = 10;
    config.fb_count = 2;

    esp_err_t err = esp_camera_init(&config);
    if (err != ESP_OK) {
        ERR("Camera init failed with error 0x%x", err);
        return false;
    }
    return true;
}

bool Camera::initSensor() {
    sensor_t *s = esp_camera_sensor_get();
    if (s == nullptr) {
        ERR("Cannot get camera sensor");
        return false;
    }

    s->set_brightness(s, 1);
    s->set_contrast(s, 2);
    s->set_saturation(s, -2);

    return true;
}

} } // mw::components