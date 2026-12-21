#include <gtest/gtest.h>
#include <src/helpers/Mutex.h>
#include <SemaphoreHandleStaticMock.h>

namespace {

using namespace testing;
using namespace mocks;
using namespace mw::helpers;

class Mutex_tests : public Test {
public:
    ~Mutex_tests() = default;
};

TEST_F(Mutex_tests, Mutex_is_nullptr) {
    auto& semaphore = SemaphoreHandleStaticMock::get();
    EXPECT_CALL(semaphore, xSemaphoreCreateMutex()).WillOnce(Return(nullptr));
    EXPECT_CALL(semaphore, xSemaphoreTake(_, _)).Times(0);
    EXPECT_CALL(semaphore, xSemaphoreGive(_)).Times(0);

    Mutex mutex;
    mutex.lock();
    mutex.unlock();
}

TEST_F(Mutex_tests, Mutex_lock_unlock_manually) {
    auto& semaphore = SemaphoreHandleStaticMock::get();
    int32_t stubSem = 1234;
    EXPECT_CALL(semaphore, xSemaphoreCreateMutex()).WillOnce(Return(&stubSem));
    EXPECT_CALL(semaphore, xSemaphoreTake(_, _)).Times(1);
    EXPECT_CALL(semaphore, xSemaphoreGive(_)).Times(1);

    Mutex mutex;
    mutex.lock();
    mutex.unlock();
}

TEST_F(Mutex_tests, Mutex_lock_unlock_by_MutexGuard) {
    auto& semaphore = SemaphoreHandleStaticMock::get();
    int32_t stubSem = 1234;
    EXPECT_CALL(semaphore, xSemaphoreCreateMutex()).WillOnce(Return(&stubSem));
    EXPECT_CALL(semaphore, xSemaphoreTake(_, _)).Times(1);
    EXPECT_CALL(semaphore, xSemaphoreGive(_)).Times(1);

    Mutex mutex;
    {
        MutexGuard guard{mutex};
    }
}

} // anonymous