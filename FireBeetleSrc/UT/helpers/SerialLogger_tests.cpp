#include <src/helpers/SerialLogger.h>
#include <SerialStaticMock.h>
#include <SemaphoreHandleStaticMock.h>
#include <DefaultTestSetUp.h>

namespace {

using namespace testing;
using namespace mocks;
using namespace mw::helpers;

class SerialLogger_tests : public DefaultTestSetUp {
public:
    ~SerialLogger_tests() = default;
};

TEST_F(SerialLogger_tests, begin_success_first) {
    auto& serialMock = SerialStaticMock::get();
    EXPECT_CALL(serialMock, isConnected()).WillOnce(Return(true));
    SerialLogger::instance().begin();
}

TEST_F(SerialLogger_tests, begin_success_a_bit_wait) {
    auto& serialMock = SerialStaticMock::get();
    EXPECT_CALL(serialMock, isConnected())
        .WillOnce(Return(false))
        .WillOnce(Return(false))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    SerialLogger::instance().begin();
}

TEST_F(SerialLogger_tests, begin_failed) {
    auto& serialMock = SerialStaticMock::get();
    EXPECT_CALL(serialMock, isConnected())
        .WillRepeatedly(Return(false));
    SerialLogger::instance().begin();

    ASSERT_TRUE(Mock::VerifyAndClearExpectations(&serialMock));
}


} // anonymous