#include <mocks/DFRobot_AXP313A_StaticMock.h>

namespace mocks {

constexpr int FAILURE = -1;

using namespace testing;

StrictMock<DFRobot_AXP313A_StaticMock>& DFRobot_AXP313A_StaticMock::get() {
    static StrictMock<DFRobot_AXP313A_StaticMock> instance;
    return instance;
}

DFRobot_AXP313A_StaticMock::DFRobot_AXP313A_StaticMock() {
    ON_CALL(*this, begin()).WillByDefault(Return(FAILURE));
}

} // mocks