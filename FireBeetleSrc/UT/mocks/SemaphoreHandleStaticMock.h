#pragma once

#include <gmock/gmock.h>

#include <FreeRTOS.h>

namespace mocks {

class SemaphoreHandleStaticMock {
public:
    SemaphoreHandleStaticMock(const SemaphoreHandleStaticMock&) = delete;
    SemaphoreHandleStaticMock& operator = (const SemaphoreHandleStaticMock&) = delete;
    SemaphoreHandleStaticMock(SemaphoreHandleStaticMock&&) = delete;
    SemaphoreHandleStaticMock& operator = (SemaphoreHandleStaticMock&&) = delete;
    ~SemaphoreHandleStaticMock() = default;

    static testing::StrictMock<SemaphoreHandleStaticMock>& get();

    MOCK_METHOD(SemaphoreHandle_t, xSemaphoreCreateMutex, (), ());
    MOCK_METHOD(BaseType_t, xSemaphoreTake, (SemaphoreHandle_t, TickType_t), ());
    MOCK_METHOD(BaseType_t, xSemaphoreGive, (SemaphoreHandle_t), ());

private:
    friend class testing::StrictMock<SemaphoreHandleStaticMock>;
    SemaphoreHandleStaticMock();
};

} // mocks