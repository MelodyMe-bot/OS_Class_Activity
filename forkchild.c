#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    // Create a child process
    pid = fork();

    if (pid < 0) {
        // Fork failed
        fprintf(stderr, "Fork Failed\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        printf("Child process (PID: %d) is running 'ls'...\n", getpid());
        // execvp takes the command and an array of arguments
        char *args[] = {"ls", NULL};
        execvp(args[0], args);
        
        // If execvp returns, it failed
        perror("execvp");
        exit(1);
    } else {
        // Parent process
        // Wait for the child to complete
        wait(NULL);
        printf("Child complete. Parent (PID: %d) exiting.\n", getpid());
    }

    return 0;
}

