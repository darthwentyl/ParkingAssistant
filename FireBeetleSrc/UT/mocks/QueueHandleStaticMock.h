#pragma once

#include <gmock/gmock.h>
#include <freertos/queue.h>

namespace mocks {

class QueueHandleStaticMock {
public:
    QueueHandleStaticMock(const QueueHandleStaticMock&) = delete;
    QueueHandleStaticMock& operator = (const QueueHandleStaticMock&) = delete;
    QueueHandleStaticMock(QueueHandleStaticMock&&) = delete;
    QueueHandleStaticMock& operator = (QueueHandleStaticMock&&) = delete;
    ~QueueHandleStaticMock() = default;

    static testing::StrictMock<QueueHandleStaticMock>& get();

    MOCK_METHOD(QueueHandle_t, xQueueCreate, (UBaseType_t, UBaseType_t), ());
    MOCK_METHOD(BaseType_t, xQueueSend, (QueueHandle_t, const void* const, TickType_t), ());
    MOCK_METHOD(BaseType_t, xQueueReceive, (QueueHandle_t, void* const, TickType_t), ());

private:
    friend class testing::StrictMock<QueueHandleStaticMock>;
    QueueHandleStaticMock();
};

} // mocks