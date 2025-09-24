// Assignment 2: Using wait() and waitpid()
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

static void print_status(const char* who, int status) {
    if (WIFEXITED(status)) {
        printf("[%s] exited normally with code %d\n", who, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("[%s] terminated by signal %d\n", who, WTERMSIG(status));
    } else if (WIFSTOPPED(status)) {
        printf("[%s] stopped by signal %d\n", who, WSTOPSIG(status));
    } else {
        printf("[%s] unknown termination status: 0x%x\n", who, status);
    }
}

int main(void) {
    pid_t c1 = fork();
    if (c1 < 0) { perror("fork c1"); return EXIT_FAILURE; }

    if (c1 == 0) {
        // child #1
        printf("[Child1] PID=%d (parent=%d)\n", getpid(), getppid());
        _exit(42); // distinct exit code
    }

    // Parent creates another child
    pid_t c2 = fork();
    if (c2 < 0) { perror("fork c2"); return EXIT_FAILURE; }

    if (c2 == 0) {
        // child #2
        printf("[Child2] PID=%d (parent=%d)\n", getpid(), getppid());
        _exit(7); // distinct exit code
    }

    // Parent: (1) wait() for any child
    int status_any = 0;
    pid_t any = wait(&status_any);
    if (any == -1) { perror("wait"); return EXIT_FAILURE; }
    printf("[Parent] wait() collected child PID=%d\n", any);
    print_status("wait(any)", status_any);

    // (2) waitpid() for a specific child (c1 first, for example)
    int status_c1 = 0;
    pid_t w1 = waitpid(c1, &status_c1, 0);
    if (w1 == -1) {
        if (errno == ECHILD) {
            printf("[Parent] Child %d already collected earlier.\n", c1);
        } else {
            perror("waitpid(c1)");
            return EXIT_FAILURE;
        }
    } else {
        printf("[Parent] waitpid() collected specific child PID=%d\n", w1);
        print_status("child1", status_c1);
    }

    // (3) Finally, reap any remaining children
    int status_rem = 0;
    pid_t w;
    while ((w = waitpid(-1, &status_rem, 0)) > 0) {
        printf("[Parent] remaining child PID=%d ", w);
        print_status("remaining", status_rem);
    }
    if (w == -1 && errno != ECHILD) { perror("waitpid(remaining)"); }

    return EXIT_SUCCESS;
}
