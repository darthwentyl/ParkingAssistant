#include <xtask.h>
#include <TaskHandleStaticMock.h>

using namespace mocks;

void vTaskDelete(TaskHandle_t xTask) {
    TaskHandleStaticMock::get().vTaskDelete(xTask);
}

BaseType_t xTaskCreate(
    TaskFunction_t pxTaskCode,
    const char* const pcName,
    const configSTACK_DEPTH_TYPE usStackDepth,
    void* const pvParameters,
    UBaseType_t uxPriority,
    TaskHandle_t* const pxCreatedTask)
{
    return TaskHandleStaticMock::get().xTaskCreate(
        pxTaskCode, pcName, usStackDepth, pvParameters, uxPriority, pxCreatedTask);
}