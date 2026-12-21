#include <WiFiStaticMock.h>

namespace mocks {

using namespace testing;

StrictMock<WiFiStaticMock>& WiFiStaticMock::get() {
    static StrictMock<WiFiStaticMock> instance;
    return instance;
}

WiFiStaticMock::WiFiStaticMock() {
    ON_CALL(*this, softAP(_, _)).WillByDefault(Return(false));
}

} // mocks