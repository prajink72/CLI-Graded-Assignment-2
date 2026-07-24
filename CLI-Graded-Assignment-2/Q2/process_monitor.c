#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#define TIMEOUT 5

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (pid == 0) {
        // Child process: simulate a task that runs longer than expected
        printf("Child running. PID = %d\n", getpid());
        sleep(10);
        printf("Child finished normally\n");
        return 0;
    }

    // Parent process
    printf("Parent monitoring child PID = %d\n", pid);
    time_t start = time(NULL);
    int status;

    while (1) {
        pid_t result = waitpid(pid, &status, WNOHANG);

        if (result == pid) {
            printf("Child exited on its own, no zombie left behind\n");
            break;
        }

        if (time(NULL) - start >= TIMEOUT) {
            printf("Child unresponsive after %d sec, sending SIGKILL\n", TIMEOUT);
            kill(pid, SIGKILL);
            waitpid(pid, &status, 0);
            printf("Child terminated and reaped\n");
            break;
        }

        sleep(1);
    }

    return 0;
}
