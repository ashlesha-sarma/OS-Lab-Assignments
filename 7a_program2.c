#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define KEY 1234

int main(int argc, char *argv[])
{
    int semid, n, i;
    FILE *fp;
    char line[256];

    struct sembuf sb;

    if (argc != 3) {
        printf("Usage: ./program2 filename N\n");
        return 1;
    }

    n = atoi(argv[2]);

    if (n <= 0) {
        printf("N must be positive.\n");
        return 1;
    }

    /* Access the existing semaphore */
    semid = semget(KEY, 1, 0666);

    if (semid == -1) {
        perror("semget");
        return 1;
    }

    for (i = 0; i < n; i++) {

        /* Wait until program1 signals */
        sb.sem_num = 0;
        sb.sem_op = -1;
        sb.sem_flg = 0;

        if (semop(semid, &sb, 1) == -1) {
            perror("semop");
            return 1;
        }

        fp = fopen(argv[1], "r");

        if (fp == NULL) {
            perror("fopen");
            return 1;
        }

        printf("\nProgram2 reading file (Iteration %d):\n", i + 1);

        while (fgets(line, sizeof(line), fp) != NULL) {
            printf("%s", line);
        }

        fclose(fp);

        printf("\nProgram2 completed reading %d time(s).\n", i + 1);
    }

    printf("\nProgram2 finished.\n");

    /* Remove the semaphore set */
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl IPC_RMID");
        return 1;
    }

    printf("Semaphore removed successfully.\n");

    return 0;
}
