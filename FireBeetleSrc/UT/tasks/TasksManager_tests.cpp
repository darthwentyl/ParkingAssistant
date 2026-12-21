#include <src/tasks/TasksManager.h>
#include <src/helpers/SerialLogger.h>
#include <SemaphoreHandleStaticMock.h>
#include <DefaultTestSetUp.h>

namespace {

using namespace testing;
using namespace mw::tasks;
using namespace mw::helpers;
using namespace mocks;

class TasksManager_tests : public DefaultTestSetUp {
public:
    ~TasksManager_tests() = default;
};

TEST_F(TasksManager_tests, register_screen_text) {
    int fd = 0xdeadbeef;
    QueueHandle_t address = &fd;
    ETaskId id = ETaskId::SCREEN_TEXT;

    TasksManager manager;
    manager.registerAddress(id, address);
    EXPECT_EQ(address, manager.getAddress(id));
}

TEST_F(TasksManager_tests, register_camera) {
    int fd = 0xdeadbeef;
    QueueHandle_t address = &fd;
    ETaskId id = ETaskId::CAMERA;

    TasksManager manager;
    manager.registerAddress(id, address);
    EXPECT_EQ(address, manager.getAddress(id));
}

TEST_F(TasksManager_tests, register_out_of_range) {
    int fd = 0xdeadbeef;
    QueueHandle_t address = &fd;
    ETaskId id = ETaskId::TASK_ID_COUNT;

    TasksManager manager;
    manager.registerAddress(id, address);
    EXPECT_EQ(nullptr, manager.getAddress(id));
}

TEST_F(TasksManager_tests, get_not_registered_address) {
    ETaskId id = ETaskId::SCREEN_TEXT;

    TasksManager manager;
    EXPECT_EQ(nullptr, manager.getAddress(id));
}

TEST_F(TasksManager_tests, get_screen_text_name) {
    ETaskId id = ETaskId::SCREEN_TEXT;

    TasksManager manager;
    EXPECT_STREQ(SCREEN_TEXT_TASK_NAME, manager.getTaskName(id));
}

TEST_F(TasksManager_tests, get_camera_name) {
    ETaskId id = ETaskId::CAMERA;

    TasksManager manager;
    EXPECT_STREQ(CAMERA_TASK_NAME, manager.getTaskName(id));
}

TEST_F(TasksManager_tests, get_out_of_range) {
    ETaskId id = ETaskId::TASK_ID_COUNT;

    TasksManager manager;
    EXPECT_STREQ(nullptr, manager.getTaskName(id));
}

TEST_F(TasksManager_tests, double_task_slot_registered) {
    int fd1 = 0xdeadbeef;
    QueueHandle_t address1 = &fd1;
    int fd2 = 0xbeefdead;
    QueueHandle_t address2 = &fd2;
    ETaskId id = ETaskId::SCREEN_TEXT;

    TasksManager manager;
    manager.registerAddress(id, address1);
    EXPECT_EQ(address1, manager.getAddress(id));
    manager.registerAddress(id, address2);
    EXPECT_EQ(address1, manager.getAddress(id));
}

} // anonymous