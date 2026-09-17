#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

/* This function is registered (via signal()) as the handler for SIGINT.
   Instead of the default action (terminate the process), this function
   runs whenever the user presses Ctrl+C. */
void sigint_handler(int signum)
{
    pid_t pid;

    printf("\nSIGINT (signal number %d) received!\n", signum);

    /* fork() creates a new child process by duplicating the calling
       process. It returns 0 in the child and the child's PID in the
       parent, so we can tell the two branches apart. */
    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        printf("CHILD  : PID = %d, PPID = %d\n", getpid(), getppid());
    }
    else {
        printf("PARENT : PID = %d, PPID = %d\n", getpid(), getppid());
    }
}

int main(void)
{
    /* signal() tells the kernel: "when this process receives SIGINT,
       call sigint_handler() instead of doing the default action." */
    signal(SIGINT, sigint_handler);

    printf("Program started. PID = %d, PPID = %d\n", getpid(), getppid());
    printf("Press Ctrl+C to send SIGINT\n");

    /* pause() simply suspends the process until any signal arrives.
       We loop forever so tpwhe process can catch SIGINT repeatedly. */
    while (1) {
        pause();
    }

    return 0;
}