#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <TaskHandleStaticMock.h>
#include <SemaphoreHandleStaticMock.h>
#include <QueueHandleStaticMock.h>

#include <src/tasks/TaskCreator.h>
#include <src/tasks/Task.h>

namespace {

using namespace testing;
using namespace mocks;
using namespace mw::tasks;

class TaskCreator_tests : public Test {
protected:
    ~TaskCreator_tests() = default;
    TaskCreator_tests()
        : stubHandler{0xdeadbeef}
        , semHandle{&stubHandler}
        , queueHandle{&stubHandler}
    {}

    void SetUp() override {
        auto& semaphore = SemaphoreHandleStaticMock::get();
        EXPECT_CALL(semaphore, xSemaphoreCreateMutex()).WillRepeatedly(Return(&semHandle));
        EXPECT_CALL(semaphore, xSemaphoreTake(_, _)).WillRepeatedly(Return(pdPASS));
        EXPECT_CALL(semaphore, xSemaphoreGive(_)).WillRepeatedly(Return(pdPASS));

        auto& queue = QueueHandleStaticMock::get();
        EXPECT_CALL(queue, xQueueCreate(_, _)).WillRepeatedly(Return(queueHandle));
    }

    class TestTask : public Task<TestTask> {
    public:
        class TestTaskMock {
        public:
            TestTaskMock(const TestTaskMock&) = delete;
            TestTaskMock& operator = (const TestTaskMock&) = delete;
            TestTaskMock(TestTaskMock&&) = delete;
            TestTaskMock& operator = (TestTaskMock&&) = delete;
            ~TestTaskMock() = default;

            static StrictMock<TestTaskMock>& get() {
                static StrictMock<TestTaskMock> instance;
                return instance;
            }
            MOCK_METHOD(void, loop, (), ());
            MOCK_METHOD(void, check_address, (QueueHandle_t), ());

        private:
            friend class StrictMock<TestTaskMock>;
            TestTaskMock() = default;
        };

        ~TestTask() = default;

        TestTask(const TestTask&) = delete;
        TestTask& operator = (const TestTask&) = delete;
        TestTask(TestTask&&) = delete;
        TestTask& operator = (TestTask&&) = delete;

        void loop() {
            TestTaskMock::get().check_address(address());
            TestTaskMock::get().check_address(getTasksManager().getAddress(ETaskId::CAMERA));
            TestTaskMock::get().loop();

        }
    };

    uint32_t stubHandler;
    SemaphoreHandle_t semHandle;
    QueueHandle_t queueHandle;
};

TEST_F(TaskCreator_tests, create) {
    TasksManager manager;
    TaskCreator<TestTask> testTask{manager, ETaskId::CAMERA};

    auto& xTaskMock = TaskHandleStaticMock::get();
    auto& testMock = TestTask::TestTaskMock::get();

    const configSTACK_DEPTH_TYPE uxStackDepth = 0;
    const UBaseType_t uxPriority = 1;
    TaskHandle_t* pxCreatedTask = nullptr;

    EXPECT_CALL(xTaskMock, xTaskCreate(_, _, _, _, _, _)).WillOnce(
        WithArgs<0, 3>(Invoke(
            [&](TaskFunction_t run, void* params) {
                run(params);
                return pdPASS;
            }
        ))
    );
    EXPECT_CALL(xTaskMock, vTaskDelete(_)).Times(1);
    EXPECT_CALL(testMock, check_address(Eq(queueHandle))).Times(2);
    EXPECT_CALL(testMock, loop()).Times(1);

    testTask.create(uxStackDepth, uxPriority, pxCreatedTask);
}

} // anonymous