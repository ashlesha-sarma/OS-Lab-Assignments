#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    pid_t child;
    int status;

    child = fork();

    if (child < 0)
    {
        printf("Fork error\n");
        exit(1);
    }

    if (child == 0)
    {
        char *args[] = {"./child", "Hello", NULL};

        printf("\nCHILD\n");
        printf("Child PID = %d\n", getpid());

        execv("./child", args);

        printf("execv error\n");
        exit(1);
    }
    else
    {
        printf("\nPARENT\n");
        printf("Parent PID = %d\n", getpid());
        printf("Child PID  = %d\n", child);

        wait(&status);

        if (WIFEXITED(status))
            printf("Child exited normally.\n");
        else
            printf("Child did not exit normally.\n");

        exit(0);
    }
}