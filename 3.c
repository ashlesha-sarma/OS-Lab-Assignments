#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

void handler(int signum)
{
    int fd[2];
    int n;
    pid_t pid;
    int value;
    int signal_id = signum;

    printf("\nSIGINT received!\n");
    printf("Enter number of Fibonacci terms: ");
    scanf("%d", &n);

    if (pipe(fd) == -1) {
        printf("pipe error");
        return;
    }

    pid = fork();

    if (pid < 0) {
        printf("fork error");
        return;
    }

    if (pid == 0) {
        int a = 0, b = 1, c, i;

        close(fd[0]);

        /* Send child PID */
        pid = getpid();
        write(fd[1], &pid, sizeof(pid));

        /* Send Fibonacci terms */
        for (i = 0; i < n; i++) {
            if (i == 0)
                value = a;
            else if (i == 1)
                value = b;
            else {
                c = a + b;
                a = b;
                b = c;
                value = c;
            }

            write(fd[1], &value, sizeof(value));
        }

        /* Send signal ID */
        write(fd[1], &signal_id, sizeof(signal_id));

        close(fd[1]);
        exit(0);
    }
    else {
        close(fd[1]);

        /* Read and display child PID */
        read(fd[0], &pid, sizeof(pid));
        printf("Child PID = %d\n", pid);

        /* Read and display Fibonacci terms */
        printf("Fibonacci Series: ");

        for (int i = 0; i < n; i++) {
            read(fd[0], &value, sizeof(value));
            printf("%d ", value);
        }

        /* Read and display signal ID */
        read(fd[0], &signal_id, sizeof(signal_id));
        printf("\nSignal ID = %d\n", signal_id);

        close(fd[0]);
    }
}

int main()
{
    signal(SIGINT, handler);

    printf("Program running. Press Ctrl+C...\n");

    while (1)
        pause();

    return 0;
}