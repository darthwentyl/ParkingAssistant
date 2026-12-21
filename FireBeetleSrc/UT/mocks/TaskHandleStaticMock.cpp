#include <TaskHandleStaticMock.h>

namespace mocks {

using namespace testing;

StrictMock<TaskHandleStaticMock>& TaskHandleStaticMock::get() {
    static StrictMock<TaskHandleStaticMock> instance;
    return instance;
}

TaskHandleStaticMock::TaskHandleStaticMock() {
    ON_CALL(*this, xTaskCreate(_, _, _, _, _, _)).WillByDefault(Return(pdFALSE));
}

} // mocks