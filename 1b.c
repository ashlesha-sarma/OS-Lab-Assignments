#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <utmp.h>

void show_users()
{
    struct utmp *u;
    int found = 0;

    setutent();

    while ((u = getutent()) != NULL)
    {
        if (u->ut_type == USER_PROCESS)
        {
            printf("Logged in user: %s\n", u->ut_user);
            found = 1;
        }
    }

    endutent();

    if (found == 0)
        printf("No logged-in users found in utmp.\n");
}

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

        if (grandchild == 0)
        {
            printf("\nGRANDCHILD\n");
            printf("Grandchild PID = %d\n", getpid());

            printf("\nLogged in users:\n");
            show_users();

            exit(0);
        }
        else
        {
            //Child waits for grandchild
            wait(NULL);
            exit(0);
        }
    }
    else
    {
        //Parent waits for child
        wait(NULL);

        printf("\nPARENT\n");
        printf("Parent PID = %d\n", getpid());
        printf("Child PID  = %d\n", child);
        printf("Child has finished.\n");

        exit(0);
    }
}