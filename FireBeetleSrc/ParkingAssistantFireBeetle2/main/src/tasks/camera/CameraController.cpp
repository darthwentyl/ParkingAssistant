#include <src/tasks/camera/CameraController.h>
#include <src/helpers/SerialLogger.h>
#include <src/messages/AnyMessage.h>

#include "DFRobot_GDL.h"
#include <esp_camera.h>

namespace mw { namespace tasks {

using namespace mw::components;
using namespace mw::messages;

constexpr uint16_t PORT = 8090;

CameraController::CameraController(TasksManager& tasksManager)
    : camera{}
    , wifiAP{PORT}
    ,tasksManager{tasksManager}
{}

bool CameraController::begin() {
    DBG();

    if (!camera.init()) {
        ERR("Cannot initialize camera");
        return false;
    }

    if (!wifiAP.open()) {
        ERR("Cannot start listening");
        return false;
    }

    return true;
}

void CameraController::stream() {
    sendStatusToScreen("C: Waiting", COLOR_RGB565_SKYBLUE);
    if (!wifiAP.accept()) {
        return;
    }
    sendStatusToScreen("C: Accepted", COLOR_RGB565_GREEN);
    while(true) {
        const camera_fb_t* frame = camera.getFrame();
        uint32_t len = static_cast<uint32_t>(frame->len);
        uint8_t header[4] = {
            static_cast<uint8_t>(len >> 24),
            static_cast<uint8_t>(len >> 16),
            static_cast<uint8_t>(len >> 8),
            static_cast<uint8_t>(len)
        };
        if (!(wifiAP.send(header, sizeof(header)) && wifiAP.send(frame->buf, frame->len))) {
            camera.releaseFrame();
            break;
        }
        camera.releaseFrame();
    }
}

void CameraController::sendStatusToScreen(const char* text, const uint16_t color) {
    AnyMessage msg;
    msg.screenText = ScreenTextMsg{};
    msg.screenText.color = color;
    msg.screenText.line = 0;
    msg.screenText.setText(text);

    const QueueHandle_t screenAddr = tasksManager.getAddress(ETaskId::SCREEN_TEXT);
    if (screenAddr != nullptr) {
        xQueueSend(
            screenAddr,
            &msg,
            pdMS_TO_TICKS(100));
    }
}


} } // mw::tasks