#pragma once

#include <gtest/gtest.h>

#include <freertos/FreeRTOS.h>

namespace mocks {

class DefaultTestSetUp : public testing::Test {
public:
    ~DefaultTestSetUp() = default;

    void SetUp() override;

private:
    int32_t sem = 0xdeadbeef;
    SemaphoreHandle_t semHandle;
};

} // mocks