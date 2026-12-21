#include <gmock/gmock.h>

namespace mocks {

class SerialStaticMock {
public:
    SerialStaticMock(const SerialStaticMock&) = delete;
    SerialStaticMock& operator = (const SerialStaticMock&) = delete;
    SerialStaticMock(SerialStaticMock&&) = delete;
    SerialStaticMock& operator = (SerialStaticMock&&) = delete;
    ~SerialStaticMock() = default;

    static testing::NiceMock<SerialStaticMock>& get();

    MOCK_METHOD(bool, isConnected, (), (const));

private:
    friend class testing::NiceMock<SerialStaticMock>;
    SerialStaticMock();
};

} // mocks