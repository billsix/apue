#include <stdio.h>   /* for printf */
#include <stdlib.h>  /* for malloc, exit */
#include <sys/ipc.h> /* for IPC_PRIVATE, IPC_RMID */
#include <sys/shm.h> /* for shmget, shmat, shmctl */

#include "apue.h"

#define ARRAY_SIZE 40000
#define MALLOC_SIZE 100000
#define SHM_SIZE 100000
#define SHM_MODE 0600 /* user read/write */

char array[ARRAY_SIZE]; /* uninitialized data = bss */

int main(void) {
    int shmid;

    printf("array[] from %p to %p\n",
           (void *)&array[0],
           (void *)&array[ARRAY_SIZE]);
    printf("stack around %p\n", (void *)&shmid);

    char *const ptr = malloc(MALLOC_SIZE);
    if (ptr == nullptr) {
        err_sys("malloc error");
    }
    printf("malloced from %p to %p\n", (void *)ptr, (void *)ptr + MALLOC_SIZE);

    shmid = shmget(IPC_PRIVATE, SHM_SIZE, SHM_MODE);
    if (shmid < 0) {
        err_sys("shmget error");
    }
    char *const shmptr = shmat(shmid, nullptr, 0);
    if (shmptr == (void *)-1) {
        err_sys("shmat error");
    }
    printf("shared memory attached from %p to %p\n",
           (void *)shmptr,
           (void *)shmptr + SHM_SIZE);

    if (shmctl(shmid, IPC_RMID, nullptr) < 0) {
        err_sys("shmctl error");
    }

    exit(0);
}
