#include <gmock/gmock.h>

namespace mocks {

class StdLibStaticMock {
public:
    StdLibStaticMock(const StdLibStaticMock&) = delete;
    StdLibStaticMock& operator = (const StdLibStaticMock&) = delete;
    StdLibStaticMock(StdLibStaticMock&&) = delete;
    StdLibStaticMock& operator = (StdLibStaticMock&&) = delete;
    ~StdLibStaticMock() = default;

    static testing::StrictMock<StdLibStaticMock>& get();

    MOCK_METHOD(int, socket, (int, int, int), ());
    MOCK_METHOD(int, bind, (int, const struct sockaddr*, socklen_t), ());
    MOCK_METHOD(int, listen, (int sockfd, int backlog), ());
    MOCK_METHOD(int, accept, (int sockfd, struct sockaddr* addr, socklen_t* addrlen), ());
    MOCK_METHOD(int, setsockopt, (int sockfd, int level, int optname, const void* optval, socklen_t optlen), ());
    MOCK_METHOD(ssize_t, send, (int sockfd, const void* buf, size_t len, int flags), ());
    MOCK_METHOD(int, close, (int fd), ());

private:
    friend class testing::StrictMock<StdLibStaticMock>;
    StdLibStaticMock();
};

} // mocks