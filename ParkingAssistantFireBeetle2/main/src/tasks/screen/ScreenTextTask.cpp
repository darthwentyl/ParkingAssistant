#include <Arduino.h>

#include "src/tasks/screen/ScreenTextTask.h"
#include "src/tasks/screen/ScreenTextController.h"
#include "src/helpers/SerialLogger.h"

namespace mw { namespace tasks {

using namespace mw::messages;
using namespace mw::helpers;
using namespace mw::components;

void ScreenTextTask::loop() {
    DBG();
    ScreenTextController controller{address()};
    while(true) {
        controller.listen();
    }
}

} } // mw::tasks