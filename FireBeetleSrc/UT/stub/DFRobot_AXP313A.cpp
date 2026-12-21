#include <mocks/DFRobot_AXP313A_StaticMock.h>
#include <DFRobot_AXP313A.h>


using namespace mocks;

int DFRobot_AXP313A::begin() {
    return DFRobot_AXP313A_StaticMock::get().begin();
}

void DFRobot_AXP313A::enableCameraPower(eCamera_t camera) {
    DFRobot_AXP313A_StaticMock::get().enableCameraPower(camera);
}