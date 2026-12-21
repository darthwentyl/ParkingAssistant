#include <queue.h>
#include <QueueHandleStaticMock.h>

using namespace mocks;

QueueHandle_t xQueueCreate(UBaseType_t uxQueueLength, UBaseType_t uxItemSize) {
    return QueueHandleStaticMock::get().xQueueCreate(uxQueueLength, uxItemSize);
}

BaseType_t xQueueSend(QueueHandle_t xQueue, const void * const pvItemToQueue, TickType_t xTicksToWait) {
    return QueueHandleStaticMock::get().xQueueSend(xQueue, pvItemToQueue, xTicksToWait);
}

BaseType_t xQueueReceive(QueueHandle_t xQueue, void * const pvBuffer, TickType_t xTicksToWait) {
    return QueueHandleStaticMock::get().xQueueReceive(xQueue, pvBuffer, xTicksToWait);
}