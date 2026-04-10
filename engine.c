#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sched.h>
#include <sys/mount.h>
#include <sys/wait.h>
#include <signal.h>

#define STACK_SIZE (1024 * 1024)

int container_func(void *arg) {
    char *rootfs = (char *)arg;

    printf("Container starting...\n");

    // change root filesystem
    chroot(rootfs);
    chdir("/");

    // mount proc
    mount("proc", "/proc", "proc", 0, NULL);

    char *args[] = {"/bin/sh", NULL};
    execvp(args[0], args);

    perror("exec failed");
    return 1;
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: %s supervisor\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "supervisor") == 0) {

        printf("Supervisor started...\n");

        while(1) {

            char *stack = malloc(STACK_SIZE);
            char *stackTop = stack + STACK_SIZE;

            pid_t pid = clone(
                container_func,
                stackTop,
                CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | SIGCHLD,
                "./rootfs-alpha"
            );

            printf("Container PID: %d\n", pid);

            sleep(10);
        }
    }

    return 0;
}
