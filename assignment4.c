// Assignment 4: Fork and Exit Status
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static void report_status(pid_t pid, int status) {
    if (WIFEXITED(status)) {
        printf("[Parent] Child %d exited normally with code %d\n", pid, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("[Parent] Child %d terminated by signal %d\n", pid, WTERMSIG(status));
    } else {
        printf("[Parent] Child %d ended with unknown status: 0x%x\n", pid, status);
    }
}

int main(void) {
    pid_t c1 = fork();
    if (c1 < 0) { perror("fork c1"); return EXIT_FAILURE; }
    if (c1 == 0) {
        _exit(10); // specific exit code
    }

    pid_t c2 = fork();
    if (c2 < 0) { perror("fork c2"); return EXIT_FAILURE; }
    if (c2 == 0) {
        _exit(77); // different exit code
    }

    int status = 0;
    pid_t w = waitpid(c1, &status, 0);
    if (w == -1) { perror("waitpid c1"); return EXIT_FAILURE; }
    report_status(w, status);

    w = waitpid(c2, &status, 0);
    if (w == -1) { perror("waitpid c2"); return EXIT_FAILURE; }
    report_status(w, status);

    return EXIT_SUCCESS;
}
