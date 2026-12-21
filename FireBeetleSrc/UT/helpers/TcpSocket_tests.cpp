#include <src/helpers/TcpSocket.h>
#include <StdLibStaticMock.h>
#include <SemaphoreHandleStaticMock.h>
#include <DefaultTestSetUp.h>

namespace {

using namespace testing;
using namespace mw::helpers;
using namespace mocks;

constexpr int32_t SUCCESS = 0;
constexpr int32_t FAILURE = -1;

class TcpSocket_tests : public DefaultTestSetUp {
public:
    ~TcpSocket_tests() = default;

protected:
    void SetUp() override {
        DefaultTestSetUp::SetUp();

        auto& stdLib = StdLibStaticMock::get();
        EXPECT_CALL(stdLib, close(_)).Times(AnyNumber());
    }
};

TEST_F(TcpSocket_tests, openConn_success) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(Eq(AF_INET), Eq(SOCK_STREAM), Eq(IPPROTO_IP))).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(Eq(sockFd), _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(Eq(sockFd), Eq(1))).WillOnce(Return(SUCCESS));

    EXPECT_TRUE(tcpSock.openConn());
}

TEST_F(TcpSocket_tests, openConn_failed_socket) {
    constexpr int16_t port = 9876;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(FAILURE));
    EXPECT_CALL(stdLib, bind(_, _, _)).Times(0);
    EXPECT_CALL(stdLib, listen(_, _)).Times(0);

    EXPECT_FALSE(tcpSock.openConn());
}

TEST_F(TcpSocket_tests, openConn_failed_bind) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(FAILURE));
    EXPECT_CALL(stdLib, listen(_, _)).Times(0);

    EXPECT_FALSE(tcpSock.openConn());
}

TEST_F(TcpSocket_tests, openConn_failed_listen) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(FAILURE));

    EXPECT_FALSE(tcpSock.openConn());
}

TEST_F(TcpSocket_tests, openConn_double_call) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));

    EXPECT_TRUE(tcpSock.openConn());
    EXPECT_TRUE(tcpSock.openConn());
}

TEST_F(TcpSocket_tests, acceptConn_success) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(Eq(sockFd), _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(Eq(clientFd), Eq(IPPROTO_TCP), Eq(TCP_NODELAY), _, _)).WillOnce(Return(SUCCESS));

    EXPECT_TRUE(tcpSock.openConn());
    EXPECT_TRUE(tcpSock.acceptConn());
}

TEST_F(TcpSocket_tests, acceptConn_accept_failed) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(FAILURE));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).Times(0);

    EXPECT_TRUE(tcpSock.openConn());
    EXPECT_FALSE(tcpSock.acceptConn());
}

TEST_F(TcpSocket_tests, acceptConn_setsockopt_failed) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(FAILURE));

    EXPECT_TRUE(tcpSock.openConn());
    EXPECT_FALSE(tcpSock.acceptConn());
}

TEST_F(TcpSocket_tests, sendTo_client_connected) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;
    const std::string data = "hello";
    std::string sendData{};

    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, send(Eq(clientFd), _, _, _)).WillOnce(
        Invoke([&](int, const void* buf, size_t, int) -> ssize_t {
            sendData.append(static_cast<const char*>(buf));
            return sendData.size();
        })
    );

    EXPECT_TRUE(tcpSock.openConn());
    EXPECT_TRUE(tcpSock.acceptConn());
    EXPECT_TRUE(tcpSock.sendTo(reinterpret_cast<const uint8_t*>(data.c_str()), data.size()));
    EXPECT_STREQ(data.c_str(), sendData.c_str());
}

TEST_F(TcpSocket_tests, sendTo_client_disconnected) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;
    const std::string data = "hello";

    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(_, _, _)).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, send(_, _, _, _)).WillOnce(Return(-1));

    EXPECT_TRUE(tcpSock.openConn());
    EXPECT_TRUE(tcpSock.acceptConn());
    EXPECT_FALSE(tcpSock.sendTo(reinterpret_cast<const uint8_t*>(data.c_str()), data.size()));
}

TEST_F(TcpSocket_tests, closeConn_success) {
    constexpr int16_t port = 9876;
    constexpr int32_t sockFd = 1234;
    constexpr int32_t clientFd = 4321;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, socket(Eq(AF_INET), Eq(SOCK_STREAM), Eq(IPPROTO_IP))).WillOnce(Return(sockFd));
    EXPECT_CALL(stdLib, bind(_, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, listen(_, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, accept(_, _, _)).WillOnce(Return(clientFd));
    EXPECT_CALL(stdLib, setsockopt(_, _, _, _, _)).WillOnce(Return(SUCCESS));
    EXPECT_CALL(stdLib, close(sockFd)).Times(1);
    EXPECT_CALL(stdLib, close(clientFd)).Times(1);

    EXPECT_TRUE(tcpSock.openConn());
    EXPECT_TRUE(tcpSock.acceptConn());
    tcpSock.closeConn();
}

TEST_F(TcpSocket_tests, closeConn_connection_not_started) {
    constexpr int16_t port = 9876;
    TcpSocket tcpSock{port};
    auto& stdLib = StdLibStaticMock::get();

    EXPECT_CALL(stdLib, close(_)).Times(0);
    EXPECT_CALL(stdLib, close(_)).Times(0);

    tcpSock.closeConn();
}

} // anonymous