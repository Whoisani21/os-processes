// Assignment 5 (fixed): Prevent zombie by reaping with wait()
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return EXIT_FAILURE; }

    if (pid == 0) {
        _exit(0);
    } else {
        int status = 0;
        pid_t w = wait(&status); // reap child
        if (w == -1) { perror("wait"); return EXIT_FAILURE; }
        printf("[Parent] Reaped child %d. No zombie remains.\n", w);
        // Keep parent alive briefly to show no zombie state
        sleep(2);
    }

    return EXIT_SUCCESS;
}
