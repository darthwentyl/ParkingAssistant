#include <DFRobot_GDL_StaticMock.h>

namespace mocks {

using namespace testing;

StrictMock<DFRobot_GDL_StaticMock>& DFRobot_GDL_StaticMock::get() {
    static StrictMock<DFRobot_GDL_StaticMock> instance;
    return instance;
}

} // mocks