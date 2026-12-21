#ifndef __TASKS_CAMERA_CAMERACONTROLLER_H__
#define __TASKS_CAMERA_CAMERACONTROLLER_H__

#include <src/components/Camera.h>
#include <src/components/WifiAP.h>
#include <src/tasks/TasksManager.h>

namespace mw { namespace tasks {

class CameraController {
public:
    CameraController(TasksManager& tasksManager);
    ~CameraController() = default;

    CameraController(const CameraController&) = delete;
    CameraController& operator = (const CameraController&) = delete;
    CameraController(CameraController&&) = delete;
    CameraController& operator = (CameraController&&) = delete;

    bool begin();
    void stream();

private:
    void sendStatusToScreen(const char* text, const uint16_t color);

    components::Camera camera;
    components::WifiAP wifiAP;
    TasksManager& tasksManager;
};

} } // mw::tasks

#endif // __TASKS_CAMERA_CAMERACONTROLLER_H__