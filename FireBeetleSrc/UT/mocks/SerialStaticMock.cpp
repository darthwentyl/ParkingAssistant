#include <SerialStaticMock.h>

namespace mocks {

using namespace testing;

NiceMock<SerialStaticMock>& SerialStaticMock::get() {
    static NiceMock<SerialStaticMock> instance;
    return instance;
}

SerialStaticMock::SerialStaticMock() {
    ON_CALL(*this, isConnected()).WillByDefault(Return(true));
}

} // mocks