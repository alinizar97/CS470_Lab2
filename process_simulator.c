#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#define NUM_CHILDREN 15

int main() {
    pid_t childPids[NUM_CHILDREN];
    int status;

    printf("Parent PID: %d\n\n", getpid());

    // 1) Create 15 child processes and store PIDs in creation order
    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            // 2) Child execution: print info + execvp() a command (or fail/abort on purpose)
            printf("Child %d | PID: %d | ", i, getpid());

            if (i == 0) {
                // Required: at least one child runs echo "Hello <Your Name>"
                printf("Command: echo \"Hello Ali Nizar\"\n");
                char *args[] = {"echo", "Hello Ali Nizar", NULL};
                execvp(args[0], args);
            } else if (i == 3 || i == 7) {
                // Required: at least two invalid commands so execvp() fails
                printf("Command: invalid_command\n");
                char *args[] = {"invalid_command", NULL};
                execvp(args[0], args);
                perror("execvp failed");
                exit(127);
            } else if (i == 10 || i == 12) {
                // Required: at least two children terminate abnormally via abort()
                printf("Command: abort()\n");
                abort();
            } else if (i == 1) {
                printf("Command: ls\n");
                char *args[] = {"ls", NULL};
                execvp(args[0], args);
            } else if (i == 2) {
                printf("Command: whoami\n");
                char *args[] = {"whoami", NULL};
                execvp(args[0], args);
            } else if (i == 4) {
                printf("Command: uname -a\n");
                char *args[] = {"uname", "-a", NULL};
                execvp(args[0], args);
            } else if (i == 5) {
                printf("Command: pwd\n");
                char *args[] = {"pwd", NULL};
                execvp(args[0], args);
            } else if (i == 6) {
                printf("Command: id\n");
                char *args[] = {"id", NULL};
                execvp(args[0], args);
            } else if (i == 8) {
                printf("Command: date\n");
                char *args[] = {"date", NULL};
                execvp(args[0], args);
            } else if (i == 9) {
                printf("Command: uptime\n");
                char *args[] = {"uptime", NULL};
                execvp(args[0], args);
            } else if (i == 11) {
                printf("Command: ps\n");
                char *args[] = {"ps", NULL};
                execvp(args[0], args);
            } else if (i == 13) {
                printf("Command: env\n");
                char *args[] = {"env", NULL};
                execvp(args[0], args);
            } else {
                // i == 14
                printf("Command: cal\n");
                char *args[] = {"cal", NULL};
                execvp(args[0], args);
            }

            // execvp only returns on error
            perror("execvp failed");
            exit(1);
        } else {
            // Parent stores PID in creation order
            childPids[i] = pid;
        }
    }

    // 3) Wait for children in creation order (not completion order)
    int normalZero = 0;
    int normalNonZero = 0;
    int signaled = 0;

    printf("\n--- Waiting for child processes (creation order) ---\n\n");

    for (int i = 0; i < NUM_CHILDREN; i++) {
        if (waitpid(childPids[i], &status, 0) < 0) {
            perror("waitpid failed");
            exit(1);
        }

        printf("Child PID %d: ", childPids[i]);

        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);
            printf("Exited normally with code %d\n", code);

            if (code == 0) normalZero++;
            else normalNonZero++;
        } else if (WIFSIGNALED(status)) {
            int sig = WTERMSIG(status);
            printf("Terminated by signal %d\n", sig);
            signaled++;
        } else {
            printf("Ended in an unexpected way\n");
        }
    }

    // 4) Summary
    printf("\n--- Summary ---\n");
    printf("Exited normally with code 0: %d\n", normalZero);
    printf("Exited normally with non-zero code: %d\n", normalNonZero);
    printf("Terminated by signal: %d\n", signaled);

    return 0;
}
