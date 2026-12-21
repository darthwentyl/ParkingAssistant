#ifndef __TASKS_TASK_H__
#define __TASKS_TASK_H__

#include "FreeRTOS.h"

#include "src/tasks/TasksManager.h"
#include "src/messages/AnyMessage.h"

#include <iostream>

namespace mw { namespace tasks {

template<class TASK_T>
class Task {
public:
    Task(TasksManager& tasksManager, ETaskId taskId);
    ~Task() = default;

    Task(const Task&) = delete;
    Task& operator = (const Task&) = delete;
    Task(Task&&) = delete;
    Task& operator = (Task&&) = delete;

    void loop();
    const char* taskName() const;

protected:
    TasksManager& getTasksManager() const;
    QueueHandle_t address() const;
    TASK_T& self();

private:
    TasksManager& tasksManager;
    ETaskId taskId;
    QueueHandle_t myAddress;
};

template<class TASK_T>
Task<TASK_T>::Task(TasksManager& tasksManager, ETaskId taskId)
    : tasksManager{tasksManager}
    , taskId{taskId}
    , myAddress{nullptr}
{}

template<class TASK_T>
void Task<TASK_T>::loop() {
    myAddress = xQueueCreate(5, sizeof(messages::AnyMessage));
    tasksManager.registerAddress(taskId, myAddress);
    self().loop();
    vTaskDelete(nullptr);
}

template<class TASK_T>
const char* Task<TASK_T>::taskName() const {
    return tasksManager.getTaskName(taskId);
}

template<class TASK_T>
TasksManager& Task<TASK_T>::getTasksManager() const {
    return tasksManager;
}

template<class TASK_T>
QueueHandle_t Task<TASK_T>::address() const {
    return myAddress;
}

template<class TASK_T>
TASK_T& Task<TASK_T>::self() {
    return static_cast<TASK_T&>(*this);
}

} } // mw::tasks

#endif // __TASKS_TASK_H__