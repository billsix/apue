#include <stdlib.h> /* for malloc, realloc */
#include <unistd.h> /* for read, close */
#include <poll.h>   /* for poll, struct pollfd, POLLIN, POLLHUP */

#include "opend.h"

#define NALLOC 10 /* # pollfd structs to alloc/realloc */

static struct pollfd *grow_pollfd(struct pollfd *pfd, int *maxfd) {
    const int oldmax = *maxfd;
    const int newmax = oldmax + NALLOC;

    pfd = realloc(pfd, newmax * sizeof(struct pollfd));
    if (pfd == nullptr) {
        err_sys("realloc error");
    }
    for (int i = oldmax; i < newmax; i++) {
        pfd[i].fd = -1;
        pfd[i].events = POLLIN;
        pfd[i].revents = 0;
    }
    *maxfd = newmax;
    return (pfd);
}

void loop(void) {
    int numfd = 1;
    int maxfd = NALLOC;

    struct pollfd *pollfd = malloc(NALLOC * sizeof(struct pollfd));
    if (pollfd == nullptr) {
        err_sys("malloc error");
    }
    for (int i = 0; i < NALLOC; i++) {
        pollfd[i].fd = -1;
        pollfd[i].events = POLLIN;
        pollfd[i].revents = 0;
    }

    /* obtain fd to listen for client requests on */
    const int listenfd = serv_listen(CS_OPEN);
    if (listenfd < 0) {
        log_sys("serv_listen error");
    }
    client_add(listenfd, 0); /* we use [0] for listenfd */
    pollfd[0].fd = listenfd;

    while (true) {
        if (poll(pollfd, numfd, -1) < 0) {
            log_sys("poll error");
        }

        if (pollfd[0].revents & POLLIN) {
            /* accept new client request */
            uid_t uid;
            const int clifd = serv_accept(listenfd, &uid);
            if (clifd < 0) {
                log_sys("serv_accept error: %d", clifd);
            }
            client_add(clifd, uid);

            /* possibly increase the size of the pollfd array */
            if (numfd == maxfd) {
                pollfd = grow_pollfd(pollfd, &maxfd);
            }
            pollfd[numfd].fd = clifd;
            pollfd[numfd].events = POLLIN;
            pollfd[numfd].revents = 0;
            numfd++;
            log_msg("new connection: uid %d, fd %d", uid, clifd);
        }

        for (int i = 1; i < numfd; i++) {
            char buf[MAXLINE];
            int nread;
            if (pollfd[i].revents & POLLHUP) {
                goto hungup;
            } else if (pollfd[i].revents & POLLIN) {
                /* read argument buffer from client */
                nread = read(pollfd[i].fd, buf, MAXLINE);
                if (nread < 0) {
                    log_sys("read error on fd %d", pollfd[i].fd);
                } else if (nread == 0) {
                hungup:
                    /* the client closed the connection */
                    log_msg("closed: uid %d, fd %d",
                            client[i].uid,
                            pollfd[i].fd);
                    client_del(pollfd[i].fd);
                    close(pollfd[i].fd);
                    if (i < (numfd - 1)) {
                        /* pack the array */
                        pollfd[i].fd = pollfd[numfd - 1].fd;
                        pollfd[i].events = pollfd[numfd - 1].events;
                        pollfd[i].revents = pollfd[numfd - 1].revents;
                        i--; /* recheck this entry */
                    }
                    numfd--;
                } else { /* process client's request */
                    handle_request(buf, nread, pollfd[i].fd, client[i].uid);
                }
            }
        }
    }
}
