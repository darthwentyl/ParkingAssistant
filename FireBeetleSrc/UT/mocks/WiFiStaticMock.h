#pragma once

#include <gmock/gmock.h>

namespace mocks {

class WiFiStaticMock {
public:
    WiFiStaticMock(const WiFiStaticMock&) = delete;
    WiFiStaticMock& operator = (const WiFiStaticMock&) = delete;
    WiFiStaticMock(WiFiStaticMock&&) = delete;
    WiFiStaticMock& operator = (WiFiStaticMock&&) = delete;
    ~WiFiStaticMock() = default;

    static testing::StrictMock<WiFiStaticMock>& get();

    MOCK_METHOD(bool, softAP, (const char*, const char*), ());

private:
    friend class testing::StrictMock<WiFiStaticMock>;
    WiFiStaticMock();
};

} // mocks