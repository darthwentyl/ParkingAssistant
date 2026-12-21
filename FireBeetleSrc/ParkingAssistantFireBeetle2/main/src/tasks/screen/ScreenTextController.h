#ifndef __TASKS_SCREEN_SCREENTEXTCONTROLLER_H__
#define __TASKS_SCREEN_SCREENTEXTCONTROLLER_H__

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include <src/components/ScreenText.h>
#include <src/messages/AnyMessage.h>

namespace mw { namespace tasks {

class ScreenTextController {
public:
    ScreenTextController(QueueHandle_t ownerAddress);
    ~ScreenTextController() = default;

    ScreenTextController(const ScreenTextController&) = delete;
    ScreenTextController& operator = (const ScreenTextController&) = delete;
    ScreenTextController(ScreenTextController&&) = delete;
    ScreenTextController& operator = (ScreenTextController&&) = delete;

    void listen();

private:
    QueueHandle_t ownerAddress;
    components::ScreenText screen;
    messages::AnyMessage received;
};

} } // mw::tasks

#endif // __TASKS_SCREEN_SCREENTEXTCONTROLLER_H__