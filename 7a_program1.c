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
        printf("Usage: ./program1 filename N\n");
        return 1;
    }

    n = atoi(argv[2]);

    if (n <= 0) {
        printf("N must be positive.\n");
        return 1;
    }

    /* Create a semaphore */
    semid = semget(KEY, 1, IPC_CREAT | IPC_EXCL | 0666);

    if (semid == -1) {
        perror("semget");
        return 1;
    }

    /* Initialize semaphore to 0 */
    if (semctl(semid, 0, SETVAL, 0) == -1) {
        perror("semctl");
        semctl(semid, 0, IPC_RMID);
        return 1;
    }

    for (i = 0; i < n; i++) {

        fp = fopen(argv[1], "r");

        if (fp == NULL) {
            perror("fopen");
            semctl(semid, 0, IPC_RMID);
            return 1;
        }

        printf("\nProgram1 reading file (Iteration %d):\n", i + 1);

        while (fgets(line, sizeof(line), fp) != NULL) {
            printf("%s", line);
        }

        fclose(fp);

        /* Signal that program1 has finished reading */
        sb.sem_num = 0;
        sb.sem_op = 1;
        sb.sem_flg = 0;

        if (semop(semid, &sb, 1) == -1) {
            perror("semop");
            return 1;
        }

        printf("\nProgram1 completed reading %d time(s).\n", i + 1);
    }

    printf("\nProgram1 finished.\n");

    return 0;
}
