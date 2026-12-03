#include <stdio.h>  /* for snprintf */
#include <string.h> /* for strerror */
#include <unistd.h> /* for close */
#include <fcntl.h>  /* for open */

#include "opend.h"

void handle_request(char *buf, int nread, int fd) {
    if (buf[nread - 1] != 0) {
        snprintf(errmsg,
                 MAXLINE - 1,
                 "request not null terminated: %*.*s\n",
                 nread,
                 nread,
                 buf);
        send_err(fd, -1, errmsg);
        return;
    }
    if (buf_args(buf, cli_args) < 0) { /* parse args & set options */
        send_err(fd, -1, errmsg);
        return;
    }
    int newfd = open(pathname, oflag);
    if (newfd < 0) {
        snprintf(errmsg,
                 MAXLINE - 1,
                 "can't open %s: %s\n",
                 pathname,
                 strerror(errno));
        send_err(fd, -1, errmsg);
        return;
    }
    if (send_fd(fd, newfd) < 0) { /* send the descriptor */
        err_sys("send_fd error");
    }
    close(newfd); /* we're done with descriptor */
}
