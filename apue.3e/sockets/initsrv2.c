#include <unistd.h>     /* for close */
#include <errno.h>      /* for errno */
#include <sys/socket.h> /* for socket, setsockopt, bind, listen, struct sockaddr, socklen_t, SOCK_STREAM, SOCK_SEQPACKET, SOL_SOCKET, SO_REUSEADDR */

int initserver(int type,
               const struct sockaddr *addr,
               socklen_t alen,
               int qlen) {
    const int fd = socket(addr->sa_family, type, 0);
    if (fd < 0) {
        return (-1);
    }
    const int reuse = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(int)) < 0) {
        goto errout;
    }
    if (bind(fd, addr, alen) < 0) {
        goto errout;
    }
    if (type == SOCK_STREAM || type == SOCK_SEQPACKET) {
        if (listen(fd, qlen) < 0) {
            goto errout;
        }
    }
    return (fd);

errout:;
    const int err = errno;
    close(fd);
    errno = err;
    return (-1);
}
