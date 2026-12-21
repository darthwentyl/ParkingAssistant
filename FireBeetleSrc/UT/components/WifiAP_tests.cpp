#include <src/components/WifiAP.h>
#include <WiFiStaticMock.h>
#include <SemaphoreHandleStaticMock.h>
#include <StdLibStaticMock.h>
#include <DefaultTestSetUp.h>

namespace {

using namespace testing;
using namespace mw::components;
using namespace mocks;

constexpr int32_t SUCCESS = 0;
constexpr int32_t FAILURE = -1;

class WifiAP_tests : public DefaultTestSetUp {
public:
    ~WifiAP_tests() = default;

protected:
    void SetUp() override {
        DefaultTestSetUp::SetUp();
        auto& stdLib = StdLibStaticMock::get();
        EXPECT_CALL(stdLib, close(_)).Times(AnyNumber());
    }
};

TEST_F(WifiAP_tests, open_success) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;

    auto& wifi = WiFiStaticMock::get();
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));

    WifiAP wifiAP{port};
    EXPECT_TRUE(wifiAP.open());
}

TEST_F(WifiAP_tests, open_failure) {
    constexpr int16_t port = 9876;

    auto& wifi = WiFiStaticMock::get();
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(FAILURE));
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));

    WifiAP wifiAP{port};
    EXPECT_FALSE(wifiAP.open());
}

TEST_F(WifiAP_tests, accept_success) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;

    auto& wifi = WiFiStaticMock::get();
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));

    WifiAP wifiAP{port};
    EXPECT_TRUE(wifiAP.open());
    EXPECT_TRUE(wifiAP.accept());
}

TEST_F(WifiAP_tests, accept_failure) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;

    auto& wifi = WiFiStaticMock::get();
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(FAILURE));
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));

    WifiAP wifiAP{port};
    EXPECT_TRUE(wifiAP.open());
    EXPECT_FALSE(wifiAP.accept());
}

TEST_F(WifiAP_tests, send_client_connected) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;
    const std::string data = "hello";
    std::string sendData{};

    auto& wifi = WiFiStaticMock::get();
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, send(_, _, _, _)).WillOnce(
        Invoke([&](int, const void* buf, size_t, int) -> ssize_t {
            sendData.append(static_cast<const char*>(buf));
            return sendData.size();
        })
    );
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));

    WifiAP wifiAP{port};
    EXPECT_TRUE(wifiAP.open());
    EXPECT_TRUE(wifiAP.accept());
    EXPECT_TRUE(wifiAP.send(reinterpret_cast<const uint8_t*>(data.c_str()), data.size()));
    EXPECT_STREQ(data.c_str(), sendData.c_str());
}

TEST_F(WifiAP_tests, send_client_disconnected) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;
    const std::string data = "hello";
    std::string sendData{};

    auto& wifi = WiFiStaticMock::get();
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, send(_, _, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));

    WifiAP wifiAP{port};
    EXPECT_TRUE(wifiAP.open());
    EXPECT_TRUE(wifiAP.accept());
    EXPECT_FALSE(wifiAP.send(reinterpret_cast<const uint8_t*>(data.c_str()), data.size()));
}

TEST_F(WifiAP_tests, close) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;

    auto& wifi = WiFiStaticMock::get();
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, close(sockFd)).Times(1);
    EXPECT_CALL(wifi, softAP(_, _)).WillOnce(Return(true));

    WifiAP wifiAP{port};
    EXPECT_TRUE(wifiAP.open());
    wifiAP.close();
}

} // anonymous