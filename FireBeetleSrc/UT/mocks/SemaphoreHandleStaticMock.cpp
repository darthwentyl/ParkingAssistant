#include <SemaphoreHandleStaticMock.h>

namespace mocks {

using namespace testing;

StrictMock<SemaphoreHandleStaticMock>& SemaphoreHandleStaticMock::get() {
    static StrictMock<SemaphoreHandleStaticMock> instance;
    return instance;
}

SemaphoreHandleStaticMock::SemaphoreHandleStaticMock() {
    ON_CALL(*this, xSemaphoreCreateMutex()).WillByDefault(Return(nullptr));
    ON_CALL(*this, xSemaphoreTake(_, _)).WillByDefault(Return(pdFALSE));
    ON_CALL(*this, xSemaphoreGive(_)).WillByDefault(Return(pdFALSE));
}

} // mocks