#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>

int main(int argc, char *argv[])
{
    pid_t target_pid;
    int signum;

    if (argc != 3) {
        printf("Usage: %s <PID> <signal_number>\n", argv[0]);
        exit(1);
    }

    target_pid = (pid_t)atoi(argv[1]);
    signum = atoi(argv[2]);

    /* kill() sends the specified signal number to the specified
       process ID. Despite the name, it does NOT always terminate
       the process -- the effect depends entirely on the signal
       number and how the target process handles it. */
    if (kill(target_pid, signum) == -1) {
        perror("kill failed");
        exit(1);
    }

    printf("Signal %d sent to process %d\n", signum, target_pid);

    return 0;
}
