#include <QueueHandleStaticMock.h>

namespace mocks {

using namespace testing;

StrictMock<QueueHandleStaticMock>& QueueHandleStaticMock::get() {
    static StrictMock<QueueHandleStaticMock> instance;
    return instance;
}

QueueHandleStaticMock::QueueHandleStaticMock() {
    ON_CALL(*this, xQueueCreate(_, _)).WillByDefault(Return(nullptr));
    ON_CALL(*this, xQueueSend(_, _, _)).WillByDefault(Return(pdFALSE));
    ON_CALL(*this, xQueueReceive(_, _, _)).WillByDefault(Return(pdFALSE));
}

} // mocks