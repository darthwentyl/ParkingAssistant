#include <src/tasks/screen/ScreenTextController.h>
#include <src/helpers/SerialLogger.h>
#include <stdio.h>

namespace mw { namespace tasks {

using namespace mw::messages;

ScreenTextController::ScreenTextController(QueueHandle_t ownerAddress)
    : ownerAddress{ownerAddress}
    , screen{}
    , received{}
{}

void ScreenTextController::listen() {
    if (xQueueReceive(ownerAddress, &received, portMAX_DELAY) == pdPASS) {
        switch (received.header.id) {
            case MsgId::SCREEN_TEXT_MSG:
                screen.display(
                    received.screenText.text,
                    received.screenText.line,
                    received.screenText.color
                );
                break;
            default:
                ERR("wrong id: %u", static_cast<uint32_t>(received.header.id));
        }
    }
}

} } // mw::tasks