#pragma once

#include <gmock/gmock.h>

#include <DFRobot_AXP313A.h>

namespace mocks {

class DFRobot_AXP313A_StaticMock {
public:
    DFRobot_AXP313A_StaticMock(const DFRobot_AXP313A_StaticMock&) = delete;
    DFRobot_AXP313A_StaticMock& operator = (const DFRobot_AXP313A_StaticMock&) = delete;
    DFRobot_AXP313A_StaticMock(DFRobot_AXP313A_StaticMock&&) = delete;
    DFRobot_AXP313A_StaticMock& operator = (DFRobot_AXP313A_StaticMock&&) = delete;
    ~DFRobot_AXP313A_StaticMock() = default;

    static testing::StrictMock<DFRobot_AXP313A_StaticMock>& get();

    MOCK_METHOD(int, begin, (), ());
    MOCK_METHOD(void, enableCameraPower, (DFRobot_AXP313A::eCamera_t), ());

private:
    friend class testing::StrictMock<DFRobot_AXP313A_StaticMock>;
    DFRobot_AXP313A_StaticMock();
};

} // mocks