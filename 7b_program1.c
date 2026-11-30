#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <unistd.h>

#define SHMKEY 1234
#define SEMKEY 5678

struct shared {
    char message[100];
    volatile int turn;
    int ready;
    int finished;
};

union semun {
    int val;
};

int main()
{
    int shmid, semid;
    int my = 0, other = 1;
    struct shared *shm;
    union semun arg;

    /* Create shared memory */
    shmid = shmget(SHMKEY, sizeof(struct shared),
                   IPC_CREAT | IPC_EXCL | 0666);

    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shm = (struct shared *)shmat(shmid, NULL, 0);

    if (shm == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    /* Create two semaphores A and B */
    semid = semget(SEMKEY, 2, IPC_CREAT | IPC_EXCL | 0666);

    if (semid == -1) {
        perror("semget");
        shmdt(shm);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    /* Initialize semaphores */
    arg.val = 0;
    semctl(semid, 0, SETVAL, arg);
    semctl(semid, 1, SETVAL, arg);

    /* Initialize shared memory */
    sprintf(shm->message, "Hello");
    shm->turn = 0;
    shm->finished = 0;
    shm->ready = 1;

    printf("Program 1 started.\n");

    /* Busy-Wait Lock */
    semctl(semid, my, SETVAL, 1);

    while (semctl(semid, other, GETVAL) == 1) {

        if (shm->turn != my) {

            semctl(semid, my, SETVAL, 0);

            while (shm->turn != my);

            semctl(semid, my, SETVAL, 1);
        }
    }

    /* Critical Section */
    printf("\nProgram 1 entered critical section.\n");
    printf("Shared memory content: %s\n", shm->message);

    shm->turn = other;
    shm->finished++;

    printf("Program 1 leaving critical section.\n");

    /* Release semaphore A */
    semctl(semid, my, SETVAL, 0);

    if (shm->finished == 2) {
        semctl(semid, 0, IPC_RMID);
        shmctl(shmid, IPC_RMID, NULL);
    }

    shmdt(shm);

    return 0;
}
