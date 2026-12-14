#include <mocks/DefaultTestSetUp.h>
#include <mocks/SemaphoreHandleStaticMock.h>

namespace mocks {

using namespace testing;

void DefaultTestSetUp::SetUp() {
    semHandle = &sem;
    auto& semaphore = SemaphoreHandleStaticMock::get();
    EXPECT_CALL(semaphore, xSemaphoreCreateMutex()).WillRepeatedly(Return(&semHandle));
    EXPECT_CALL(semaphore, xSemaphoreTake(_, _)).WillRepeatedly(Return(pdPASS));
    EXPECT_CALL(semaphore, xSemaphoreGive(_)).WillRepeatedly(Return(pdPASS));
}

} // mocks