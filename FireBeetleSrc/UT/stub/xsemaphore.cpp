#include <xsemaphore.h>
#include <SemaphoreHandleStaticMock.h>

using namespace mocks;

SemaphoreHandle_t xSemaphoreCreateMutex() {
    return SemaphoreHandleStaticMock::get().xSemaphoreCreateMutex();
}

BaseType_t xSemaphoreTake(SemaphoreHandle_t xSemaphore, TickType_t xTicksToWait) {
    return SemaphoreHandleStaticMock::get().xSemaphoreTake(xSemaphore, xTicksToWait);
}

BaseType_t xSemaphoreGive(SemaphoreHandle_t xSemaphore) {
    return SemaphoreHandleStaticMock::get().xSemaphoreGive(xSemaphore);
}
