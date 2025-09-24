// Assignment 3: Understanding atexit()
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void cleanup1(void) {
    puts("[atexit] cleanup1 called");
}

static void cleanup2(void) {
    puts("[atexit] cleanup2 called");
}

int main(int argc, char** argv) {
    if (atexit(cleanup1) != 0 || atexit(cleanup2) != 0) {
        perror("atexit");
        return EXIT_FAILURE;
    }

    puts("[main] Registered cleanup1 and cleanup2 (LIFO order on exit).");

    if (argc > 1) {
        if (argv[1][0] == 'a') {
            puts("[main] Exiting early via exit(0)...");
            exit(0);
        } else if (argv[1][0] == 'b') {
            puts("[main] Doing some work, then exit(0)...");
            // simulate work
            sleep(1);
            exit(0);
        }
    }

    puts("[main] Returning from main (equivalent to exit(EXIT_SUCCESS))...");
    return EXIT_SUCCESS;
}
