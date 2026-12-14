#include <src/tasks/camera/CameraTask.h>
#include <src/tasks/camera/CameraController.h>
#include <src/helpers/SerialLogger.h>


namespace mw { namespace tasks {


void CameraTask::loop() {
    DBG();

    CameraController controller{getTasksManager()};
    if (!controller.begin()) {
        ERR("CameraController begin error");
        return;
    }

    while(true) {
        controller.stream();
    }
}

} } // mw::tasks