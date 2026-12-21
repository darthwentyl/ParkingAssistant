#pragma once

enum eCamera_t {
    eOV2640,
    e0V7725
};

class DFRobot_AXP313A {
public:
    enum eCamera_t {
        eOV2640,
        e0V7725
    };

    int begin();
    void enableCameraPower(eCamera_t camera);
};