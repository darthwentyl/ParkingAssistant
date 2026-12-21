#ifndef __TASKS_TASKSMANAGER_H__
#define __TASKS_TASKSMANAGER_H__

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include "src/tasks/TaskNameDef.h"
#include "src/helpers/Mutex.h"

#include <array>

namespace mw { namespace tasks {

class TasksManager {
public:
    TasksManager();
    ~TasksManager() = default;

    TasksManager(const TasksManager&) = delete;
    TasksManager& operator = (const TasksManager&) = delete;
    TasksManager(TasksManager&&) = delete;
    TasksManager& operator = (TasksManager&&) = delete;

    void registerAddress(ETaskId taskId, QueueHandle_t address);
    QueueHandle_t getAddress(ETaskId taskId) const;
    const char* getTaskName(ETaskId taskId) const;

private:
    mutable helpers::Mutex mutex;

    std::array<
        std::pair<const char*, QueueHandle_t>,
        static_cast<std::size_t>(ETaskId::TASK_ID_COUNT)
    > taskSlots {{
        {SCREEN_TEXT_TASK_NAME, nullptr},
        {CAMERA_TASK_NAME, nullptr}
    }};
};

} } // mw::tasks

#endif // __TASKS_TASKSMANAGER_H__