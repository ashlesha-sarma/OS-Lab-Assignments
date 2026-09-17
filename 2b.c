#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

/* Same handler as 2(a), but now shared across many signal numbers.
   It prints which signal ID was actually received, then forks a
   child exactly like assignment 2(a) required. */
void generic_handler(int signum)
{
    pid_t pid;

    printf("\nSignal received! Signal ID = %d\n", signum);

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
    int sig;

    /* Register the same handler for every signal number from 1 to 31,
       EXCEPT SIGKILL (9) and SIGSTOP (19 on Linux). These two are
       enforced directly by the kernel and can never be caught, blocked,
       or ignored by any process -- signal() would fail (or be ignored)
       if we tried. */
    for (sig = 1; sig <= 31; sig++) {
        if (sig == SIGKILL || sig == SIGSTOP)
            continue;
        signal(sig, generic_handler);
    }

    printf("Program started. PID = %d, PPID = %d\n", getpid(), getppid());
    printf("Waiting for signals. Send one using ./send_kill %d <signal_number>\n", getpid());

    while (1) {
        pause();
    }

    return 0;
}