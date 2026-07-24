#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t pid1, pid2;

    pid1 = fork();

    if (pid1 == 0) {
        printf("Child 1 (PID: %d) is running...\n", getpid());
        sleep(3);
        printf("Child 1 finished.\n");
        exit(0);
    }

    pid2 = fork();

    if (pid2 == 0) {
        printf("Child 2 (PID: %d) is running...\n", getpid());
        sleep(15);
        printf("Child 2 finished.\n");
        exit(0);
    }

    printf("Parent is monitoring child processes...\n");

    sleep(5);

    if (kill(pid2, 0) == 0) {
        printf("Child 2 is unresponsive. Terminating...\n");
        kill(pid2, SIGKILL);
    }

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    printf("All child processes handled successfully.\n");

    return 0;
}
