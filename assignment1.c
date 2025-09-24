#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // Child
        printf("[Child] PID=%d (parent PID=%d)\n", getpid(), getppid());
        // Child exits immediately
        exit(EXIT_SUCCESS);
    } else {
        // Parent: prints its PID without waiting
        printf("[Parent] PID=%d (just forked child PID=%d)\n", getpid(), pid);
        // Explicitly avoid waiting here to meet the spec
        // (On some systems the child may outlive the parent momentarily.)
    }

    return EXIT_SUCCESS;
}
