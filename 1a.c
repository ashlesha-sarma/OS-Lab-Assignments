#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main()
{
    pid_t child, grandchild;

    child = fork();

    if (child < 0)
    {
        printf("Fork error\n");
        exit(1);
    }

    if (child == 0)
    {
        printf("\nCHILD\n");
        printf("Child PID  = %d\n", getpid());
        printf("Parent PID = %d\n", getppid());

        grandchild = fork();

        if (grandchild < 0)
        {
            printf("Fork error\n");
            exit(1);
        }

        else if (grandchild == 0)
        {
            printf("\nGRANDCHILD\n");
            printf("Grandchild PID = %d\n", getpid());
            printf("Child (Parent of grandchild) PID     = %d\n", getppid());
            printf("Roll No        = CSB24013\n");

            exit(0);
        }
        else
        {
            printf("Grandchild PID = %d\n", grandchild);

            sleep(1);

            exit(0);
        }
    }
    else
    {
        //parent process
        printf("\nPARENT\n");
        printf("Parent PID  = %d\n", getpid());
        printf("Parent PPID = %d\n", getppid());
        printf("Child PID   = %d\n", child);

        printf("\nTotal child processes = 1\n");
        printf("Total grandchild processes = 1\n");

        sleep(2);

        exit(0);
    }
}