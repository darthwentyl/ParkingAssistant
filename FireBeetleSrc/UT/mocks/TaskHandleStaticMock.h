#include <gmock/gmock.h>

#include <xtask.h>

namespace mocks {

class TaskHandleStaticMock {
public:
    TaskHandleStaticMock(const TaskHandleStaticMock&) = delete;
    TaskHandleStaticMock& operator = (const TaskHandleStaticMock&) = delete;
    TaskHandleStaticMock(TaskHandleStaticMock&&) = delete;
    TaskHandleStaticMock& operator = (TaskHandleStaticMock&&) = delete;
    ~TaskHandleStaticMock() = default;

    static testing::StrictMock<TaskHandleStaticMock>& get();

    MOCK_METHOD(void, vTaskDelete, (TaskHandle_t xTask), ());
    MOCK_METHOD(BaseType_t, xTaskCreate, (TaskFunction_t pxTaskCode,
                                const char* const pcName,
                                const configSTACK_DEPTH_TYPE usStackDepth,
                                void* const pvParameters,
                                UBaseType_t uxPriority,
                                TaskHandle_t* const pxCreatedTask), ());

private:
    friend class testing::StrictMock<TaskHandleStaticMock>;
    TaskHandleStaticMock();
};

} // mocks