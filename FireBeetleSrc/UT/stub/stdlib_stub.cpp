#include <StdLibStaticMock.h>

extern "C" {

using namespace mocks;

int socket(int domain, int type, int protocol) {
    return StdLibStaticMock::get().socket(domain, type, protocol);
}

int bind(int sockfd, const struct sockaddr* addr, socklen_t addrlen) {
    return StdLibStaticMock::get().bind(sockfd, addr, addrlen);
}

int listen(int sockfd, int backlog) {
    return StdLibStaticMock::get().listen(sockfd, backlog);
}

int accept(int sockfd, struct sockaddr* addr, socklen_t* addrlen) {
    return StdLibStaticMock::get().accept(sockfd, addr, addrlen);
}

int setsockopt(int sockfd, int level, int optname, const void* optval, socklen_t optlen) {
    return StdLibStaticMock::get().setsockopt(sockfd, level, optname, optval, optlen);
}

ssize_t send(int sockfd, const void* buf, size_t len, int flags) {
     return StdLibStaticMock::get().send(sockfd, buf, len, flags);
}

int close(int fd) {
    return StdLibStaticMock::get().close(fd);
}


} // extern "C"