#pragma once

#include <cstdint>
#include <ledc_types.h>
#include <sensor.h>
#include <esp_err.h>

enum camera_fb_location_t {
    CAMERA_FB_IN_PSRAM,
    CAMERA_FB_IN_DRAM
};

enum camera_grab_mode_t {
    CAMERA_GRAB_WHEN_EMPTY,
    CAMERA_GRAB_LATEST
};

struct camera_fb_t {
    uint8_t * buf;
    std::size_t len;
    std::size_t width;
    std::size_t height;
    pixformat_t format;
    // struct timeval timestamp;
};

struct camera_config_t {
    int pin_pwdn;
    int pin_reset;
    int pin_xclk;
    int pin_sccb_sda;
    int pin_sccb_scl;
    int pin_d7;
    int pin_d6;
    int pin_d5;
    int pin_d4;
    int pin_d3;
    int pin_d2;
    int pin_d1;
    int pin_d0;
    int pin_vsync;
    int pin_href;
    int pin_pclk;
    int xclk_freq_hz;
    ledc_timer_t ledc_timer;
    ledc_channel_t ledc_channel;

    pixformat_t pixel_format;
    framesize_t frame_size;

    int jpeg_quality;
    std::size_t fb_count;
    camera_fb_location_t fb_location;
    camera_grab_mode_t grab_mode;

    int sccb_i2c_port;
    std::size_t jpeg_buffer_size;
};


bool psramFound();
esp_err_t esp_camera_init(const camera_config_t* config);
sensor_t* esp_camera_sensor_get();
camera_fb_t* esp_camera_fb_get();
void esp_camera_fb_return(camera_fb_t * fb);