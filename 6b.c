#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/times.h>

int main()
{
    pid_t pid;
    struct timeval start, finish;
    struct tms before, after;
    FILE *fp;
    long ticks;

    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0)
    {
        fp = fopen("process_time.txt", "w");

        if (fp == NULL) {
            perror("fopen");
            exit(1);
        }

        gettimeofday(&start, NULL);
        times(&before);

        fprintf(fp, "Child Process ID: %d\n", getpid());
        fprintf(fp, "Submission Time: %ld seconds\n", (long)start.tv_sec);

        //loop performed by child
        long long i;
        for (i = 0; i < 1000000000ULL; i++);

        gettimeofday(&finish, NULL);
        times(&after);

        ticks = sysconf(_SC_CLK_TCK); //clock ticks per sec

        fprintf(fp, "Finished Time: %ld seconds\n", (long)finish.tv_sec);

        fprintf(fp, "Elapsed Time: %.6f seconds\n",
                (finish.tv_sec - start.tv_sec) +
                (finish.tv_usec - start.tv_usec) / 1000000.0);

        fprintf(fp, "User CPU Time: %.4f seconds\n",
                (double)(after.tms_utime - before.tms_utime) / ticks);

        fprintf(fp, "System CPU Time: %.4f seconds\n",
                (double)(after.tms_stime - before.tms_stime) / ticks);

        fclose(fp);

        printf("Child process completed.\n");
        exit(0);
    }
    else
    {
        wait(NULL);
        printf("Child process finished.\n");
        printf("Details saved in process_time.txt\n");
    }

    return 0;
}
