#include <StdLibStaticMock.h>

namespace mocks {

using namespace testing;

constexpr int FAILURE = -1;

StrictMock<StdLibStaticMock>& StdLibStaticMock::get() {
    static StrictMock<StdLibStaticMock> instance;
    return instance;
}

StdLibStaticMock::StdLibStaticMock() {
    ON_CALL(*this, socket(_, _, _)).WillByDefault(Return(FAILURE));
    ON_CALL(*this, bind(_, _, _)).WillByDefault(Return(FAILURE));
    ON_CALL(*this, listen(_, _)).WillByDefault(Return(FAILURE));
    ON_CALL(*this, accept(_, _, _)).WillByDefault(Return(FAILURE));
    ON_CALL(*this, setsockopt(_, _, _, _, _)).WillByDefault(Return(FAILURE));
    ON_CALL(*this, send(_, _, _, _)).WillByDefault(Return(FAILURE));
    ON_CALL(*this, close(_)).WillByDefault(Return(FAILURE));
}

} // mocks