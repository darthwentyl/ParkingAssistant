#include "src/tasks/TasksManager.h"
#include "src/tasks/TaskNameDef.h"
#include "src/helpers/SerialLogger.h"

namespace mw { namespace tasks {

using namespace mw::helpers;

TasksManager::TasksManager()
    : mutex{}
{}

void TasksManager::registerAddress(ETaskId taskId, QueueHandle_t address) {
    const auto slot = static_cast<std::size_t>(taskId);
    if (slot >= taskSlots.size()) {
        ERR("taskId: %zu is out of range", slot);
        return;
    }
    if (taskSlots[slot].second != nullptr) {
        ERR("task %s has already registered", taskSlots[slot].first);
        return;
    }

    MutexGuard guard{mutex};
    taskSlots[slot].second = address;
}

QueueHandle_t TasksManager::getAddress(ETaskId taskId) const {
    MutexGuard guard{mutex};
    const auto slot = static_cast<std::size_t>(taskId);
    if (slot >= taskSlots.size()) {
        ERR("taskId: %zu is out of range", slot);
        return nullptr;
    }
    return taskSlots[slot].second;
}

const char* TasksManager::getTaskName(ETaskId taskId) const {
    MutexGuard guard{mutex};
    const auto slot = static_cast<std::size_t>(taskId);
    if (slot >= taskSlots.size()) {
        ERR("taskId: %zu is out of range", slot);
        return nullptr;
    }
    return taskSlots[slot].first;
}

} } // mw::tasks